#ifdef NDEBUG
#undef NDEBUG
#endif
#include <array>
#include <cassert>
#include <cstddef>
#include <span>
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

#if defined(TEST_PREPARE_V3) || (!defined(USE_MODULE) && SQLITE_VERSION_NUMBER >= 3020000)
static void test_prepare_v3() {
    auto db = sqlite3_open(":memory:");
    const auto flags = SQLITE_PREPARE_PERSISTENT;

    auto stmt = sqlite3_prepare_v3(db, "SELECT 42", flags);
    assert(sqlite3_step(stmt) == SQLITE_ROW);
    assert(sqlite3_column_int(stmt, 0) == 42);
    assert(sqlite3_prepare_v3(db, "SELECT 0", flags, &stmt) == SQLITE_MISUSE);

    auto view_stmt = sqlite3_prepare_v3(db.get(), std::string_view{"SELECT 7!", 8}, flags);
    assert(sqlite3_step(view_stmt) == SQLITE_ROW);
    assert(sqlite3_column_int(view_stmt, 0) == 7);

    sqlite3_stmt_ptr out;
    const std::string sql = "SELECT 8; SELECT 9";
    const char *tail = nullptr;
    assert(sqlite3_prepare_v3(db, sql.c_str(), -1, flags, &out, &tail) == SQLITE_OK);
    assert(tail == sql.data() + 9);
    assert(sqlite3_finalize(out) == SQLITE_OK);
    assert(sqlite3_prepare_v3(db, sql, flags, &out) == SQLITE_OK);
    assert(sqlite3_finalize(out) == SQLITE_OK);

    const std::string_view with_nul{"SELECT 1\0SELECT 2", 17};
    assert(sqlite3_prepare_v3(db, with_nul, flags, &out) == SQLITE_MISUSE);
    assert(!out);
    assert(!sqlite3_prepare_v3(db, std::string_view{}, flags));
    try {
        (void)sqlite3_prepare_v3(db, "SELECT FROM", flags);
        assert(false);
    } catch (const sqlite3_error &error) {
        assert(error.code() != SQLITE_OK);
    }
}
#endif

static void test_view_bindings() {
    auto db = sqlite3_open(":memory:");
    const std::array payload{std::byte{0x12}, std::byte{0x34}};
    char borrowed[] = "before";
    char copied[] = "copy";
    auto stmt = sqlite3_prepare_v2(db, "SELECT :blob, :empty, :borrowed, :copied, NULL, ''");
    const auto index = sqlite3_bind_parameter_index(stmt, std::string_view{":blob-extra", 5});
    assert(index == 1);
    assert(sqlite3_bind_parameter_index(stmt, std::string_view{":blob\0x", 7}) == 0);
    assert(sqlite3_bind_blob(stmt, index, std::span{payload}) == SQLITE_OK);
    assert(sqlite3_bind_blob(stmt, 2, std::span<const std::byte>{}) == SQLITE_OK);
    assert(sqlite3_bind_text(stmt, 3, std::string_view{borrowed}, SQLITE_STATIC) == SQLITE_OK);
    assert(sqlite3_bind_text(stmt, 4, copied, SQLITE_TRANSIENT) == SQLITE_OK);
    copied[0] = 'X';
    assert(sqlite3_step(stmt) == SQLITE_ROW);
    assert(sqlite3_column_count(stmt) == 6);
    assert(std::string_view{sqlite3_column_name(stmt, 0)} == ":blob");
    auto blob = sqlite3_column_blob_view(stmt, 0);
    assert(blob && blob->size() == payload.size() && (*blob)[1] == payload[1]);
    auto empty_blob = sqlite3_column_blob_view(stmt, 1);
    assert(sqlite3_column_type(stmt, 1) == SQLITE_BLOB && empty_blob && empty_blob->empty());
    std::string_view text;
    assert(sqlite3_column_string_view(stmt, 2, text) == SQLITE_OK && text == "before");
    assert(sqlite3_column_string_view(stmt, 3, text) == SQLITE_OK && text == "copy");
    assert(sqlite3_column_string_view(stmt, 4, text) == SQLITE_OK && text.data() == nullptr);
    assert(sqlite3_column_string_view(stmt, 5, text) == SQLITE_OK && text.empty() && text.data());
    assert(sqlite3_libversion_number() >= 3008007);
}

static void test_blob_and_backup() {
    auto db = sqlite3_open(":memory:");
    auto destination = sqlite3_open(":memory:");
    assert(sqlite3_exec(db, "CREATE TABLE blobs(data BLOB);"
                            "INSERT INTO blobs VALUES (zeroblob(2)), (X'ABCD');") == SQLITE_OK);
    auto blob = sqlite3_blob_open(db, "main", "blobs", "data", 1, 1);
    assert(sqlite3_blob_bytes(blob) == 2);
    assert(sqlite3_blob_write(blob, "hi", 2, 0) == SQLITE_OK);
    assert(sqlite3_blob_reopen(blob, 2) == SQLITE_OK);
    std::array<unsigned char, 2> buffer{};
    assert(sqlite3_blob_read(blob, buffer.data(), 2, 0) == SQLITE_OK);
    assert(buffer[0] == 0xAB && buffer[1] == 0xCD);
    assert(sqlite3_blob_close(blob) == SQLITE_OK && !blob);

    auto backup = sqlite3_backup_init(destination, "main", db, "main");
    assert(sqlite3_backup_init(destination, "main", db, "main", &backup) == SQLITE_MISUSE);
    assert(sqlite3_backup_step(backup, -1) == SQLITE_DONE);
    assert(sqlite3_backup_remaining(backup) == 0 && sqlite3_backup_pagecount(backup) > 0);
    assert(sqlite3_backup_finish(backup) == SQLITE_OK && !backup);
    auto stmt = sqlite3_prepare_v2(destination, "SELECT data FROM blobs WHERE rowid=1");
    assert(sqlite3_step(stmt) == SQLITE_ROW);
    assert(sqlite3_column_string_view(stmt, 0) == "hi");
}

#if defined(TEST_OWNED_VALUE) || (!defined(USE_MODULE) && SQLITE_VERSION_NUMBER >= 3008011)
static void test_owned_value() {
    auto db = sqlite3_open(":memory:");
    auto source = sqlite3_prepare_v2(db, "SELECT 42, NULL");
    assert(sqlite3_step(source) == SQLITE_ROW);
    auto value = sqlite3_value_dup_owned(sqlite3_column_value(source, 0));
    auto null = sqlite3_value_dup_owned(sqlite3_column_value(source, 1));
    assert(sqlite3_finalize(source) == SQLITE_OK);
    assert(value && sqlite3_value_int(value) == 42);
    assert(null && sqlite3_value_type(null) == SQLITE_NULL);
    auto stmt = sqlite3_prepare_v2(db, "SELECT ?1");
    assert(sqlite3_bind_value(stmt, 1, value) == SQLITE_OK);
    sqlite3_value_free(value);
    assert(!value && sqlite3_step(stmt) == SQLITE_ROW);
    assert(sqlite3_column_int(stmt, 0) == 42);
}
#endif

static void test_transactions() {
    auto db = sqlite3_open(":memory:");
    assert(sqlite3_exec(db, "PRAGMA foreign_keys = ON;"
                            "CREATE TABLE parent(id INTEGER PRIMARY KEY);"
                            "CREATE TABLE child(id REFERENCES parent(id)"
                            " DEFERRABLE INITIALLY DEFERRED);") == SQLITE_OK);
    {
        sqlite3_transaction transaction{db, sqlite3_transaction_mode::immediate};
        assert(sqlite3_exec(db, "INSERT INTO parent VALUES (1)") == SQLITE_OK);
        try {
            sqlite3_transaction nested{db};
            assert(false);
        } catch (const sqlite3_error &error) {
            assert(error.code() == SQLITE_ERROR);
        }
        transaction.commit();
    }
    {
        sqlite3_transaction transaction{db};
        assert(sqlite3_exec(db, "INSERT INTO parent VALUES (5)") == SQLITE_OK);
    }
    try {
        sqlite3_transaction transaction{db.get()};
        assert(sqlite3_exec(db, "INSERT INTO parent VALUES (2)") == SQLITE_OK);
        throw 2;
    } catch (int value) {
        assert(value == 2);
    }
    {
        sqlite3_transaction transaction{db, sqlite3_transaction_mode::exclusive};
        assert(sqlite3_exec(db, "INSERT INTO child VALUES (3)") == SQLITE_OK);
        try {
            transaction.commit();
            assert(false);
        } catch (const sqlite3_error &error) {
            assert(error.code() == SQLITE_CONSTRAINT);
        }
    }
    {
        sqlite3_transaction transaction{db};
        assert(sqlite3_exec(db, "INSERT INTO parent VALUES (4)") == SQLITE_OK);
        transaction.rollback();
    }
    auto stmt = sqlite3_prepare_v2(db, "SELECT id FROM parent UNION ALL SELECT id FROM child");
    assert(sqlite3_step(stmt) == SQLITE_ROW);
    assert(sqlite3_column_int(stmt, 0) == 1);
    assert(sqlite3_step(stmt) == SQLITE_DONE);
}

int main() {
    test_transactions();
    test_view_bindings();
    test_blob_and_backup();
#if defined(TEST_OWNED_VALUE) || (!defined(USE_MODULE) && SQLITE_VERSION_NUMBER >= 3008011)
    test_owned_value();
#endif
#if defined(TEST_PREPARE_V3) || (!defined(USE_MODULE) && SQLITE_VERSION_NUMBER >= 3020000)
    test_prepare_v3();
#endif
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
