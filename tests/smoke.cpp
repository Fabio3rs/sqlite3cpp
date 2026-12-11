#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <string>
#include <string_view>
#ifdef USE_MODULE
import sqlite3;
#else
#include "sqlite3.hpp"
#endif
static void test_string_inputs() {
    const std::string path = ":memory:";
    auto db = sqlite3_open(path);
    auto view_db = sqlite3_open_v2(std::string_view{":memory:ignored", 8},
                                   SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE);
    assert(view_db);
    assert(sqlite3_open(":memory:", nullptr) == SQLITE_MISUSE);

    const std::string with_nul{":memory:\0ignored", 16};
    sqlite3_db_ptr rejected;
    assert(sqlite3_open(with_nul, &rejected) == SQLITE_MISUSE && !rejected);
    assert(sqlite3_prepare_v2(db, std::string_view{with_nul}, nullptr) == SQLITE_MISUSE);

    const char sql[] = {'S', 'E', 'L', 'E', 'C', 'T', ' ', '7'};
    auto stmt = sqlite3_prepare_v2(db, std::string_view{sql, sizeof(sql)});
    assert(sqlite3_step(stmt) == SQLITE_ROW);
    assert(sqlite3_column_int(stmt, 0) == 7);

    auto owned_stmt = sqlite3_prepare_v2(db.get(), std::string{"SELECT 8"});
    assert(sqlite3_step(owned_stmt) == SQLITE_ROW);
    assert(sqlite3_column_int(owned_stmt, 0) == 8);

    sqlite3_stmt_ptr rejected_stmt;
    assert(sqlite3_prepare_v2(db, with_nul, &rejected_stmt) == SQLITE_MISUSE);
    assert(!rejected_stmt);
    assert(sqlite3_exec(db, std::string_view{sql, sizeof(sql)}) == SQLITE_OK);
    assert(sqlite3_exec(db, with_nul) == SQLITE_MISUSE);
}

static void test_prepare_tail_and_column_values() {
    auto db = sqlite3_open(":memory:");
    assert(sqlite3_exec(db, nullptr) == SQLITE_OK);

    const char sql[] = "SELECT ?1, '', x'', 'a' || char(0) || 'b'; SELECT 42;";
    const char *tail = nullptr;
    sqlite3_stmt_ptr first;
    assert(sqlite3_prepare_v2(db, sql, sizeof(sql) - 1, &first, &tail) == SQLITE_OK);
    assert(tail == std::string_view(sql).data() + std::string_view(sql).find(';') + 1);
    assert(sqlite3_bind_text(first, 1, nullptr) == SQLITE_OK);
    const char *null_text = nullptr;
    assert(sqlite3_bind_text(first.get(), 1, null_text) == SQLITE_OK);
    assert(sqlite3_step(first) == SQLITE_ROW);
    assert(sqlite3_column_type(first, 0) == SQLITE_NULL);
    assert(!sqlite3_column_optional_string(first, 0));
    assert(!sqlite3_column_blob_view(first, 0));
    assert(sqlite3_column_type(first, 1) == SQLITE_TEXT);
    const auto empty_text = sqlite3_column_optional_string(first, 1);
    assert(empty_text && empty_text->empty());
    assert(sqlite3_column_type(first, 2) == SQLITE_BLOB);
    const auto empty_blob = sqlite3_column_blob_view(first, 2);
    assert(empty_blob && empty_blob->empty());
    assert(sqlite3_column_string_view(first, 3) == std::string_view("a\0b", 3));
    assert(sqlite3_column_string(first, 3) == std::string("a\0b", 3));

    auto second = sqlite3_prepare_v2(db, tail);
    assert(sqlite3_stmt_readonly(second));
    assert(sqlite3_step(second) == SQLITE_ROW);
    assert(sqlite3_column_int64(second, 0) == 42);
}

int main() {
    test_string_inputs();
    test_prepare_tail_and_column_values();
    sqlite3 *raw = nullptr;
    assert(sqlite3_open(":memory:", &raw) == SQLITE_OK);
    assert(sqlite3_close(raw) == SQLITE_OK);
    sqlite3_db_ptr db;
    assert(sqlite3_open(":memory:", &db) == SQLITE_OK);
    assert(sqlite3_open(":memory:", &db) == SQLITE_MISUSE);
    auto db2 = sqlite3_open_v2(":memory:", SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE);
    sqlite3_stmt_ptr stmt;
    assert(sqlite3_prepare_v2(db, "SELECT ?1, ?2", &stmt) == SQLITE_OK);
    assert(sqlite3_bind_int(stmt, 1, 42) == SQLITE_OK);
    assert(sqlite3_bind_text(stmt, 2, std::string_view{}) == SQLITE_OK);
    assert(sqlite3_step(stmt) == SQLITE_ROW);
    assert(sqlite3_column_int(stmt, 0) == 42);
    assert(sqlite3_column_text(stmt, 1) && *sqlite3_column_text(stmt, 1) == '\0');
    assert(sqlite3_close(db) == SQLITE_BUSY && db);
    assert(sqlite3_step(stmt) == SQLITE_DONE);
    assert(sqlite3_finalize(stmt) == SQLITE_OK && !stmt);
    assert(sqlite3_close(db) == SQLITE_OK && !db);
    auto empty = sqlite3_prepare_v2(db2, "-- only a comment");
    assert(!empty);
    sqlite3_db_ptr fail;
    assert(sqlite3_open_v2("/nonexistent_dir_4c77a/abc.db", &fail, SQLITE_OPEN_READONLY) !=
           SQLITE_OK);
    assert(fail && sqlite3_errmsg(fail));
    try {
        auto x = sqlite3_open("/nonexistent_dir_4c77a/abc.db");
        assert(false);
    } catch (const sqlite3_error &e) {
        assert(e.code() != SQLITE_OK);
    }
    sqlite3_errmsg_ptr error;
    assert(sqlite3_exec(db2, "nonsense", nullptr, nullptr, &error) != SQLITE_OK && error);
    auto live = sqlite3_prepare_v2(db2, "SELECT 1");
    assert(sqlite3_close_v2(db2) == SQLITE_OK && !db2);
    assert(sqlite3_finalize(live) == SQLITE_OK);
}
