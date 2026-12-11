#pragma once
#include <cstddef>
#include <limits>
#include <memory>
#include <sqlite3.h>
#include <stdexcept>
#include <string>
#include <string_view>

struct SQLiteClose {
    void operator()(sqlite3 *p) const noexcept { ::sqlite3_close_v2(p); }
};
struct SQLiteFinalizer {
    void operator()(sqlite3_stmt *p) const noexcept { ::sqlite3_finalize(p); }
};
struct SQLiteFree {
    void operator()(void *p) const noexcept { ::sqlite3_free(p); }
};
using sqlite3_db_ptr = std::unique_ptr<sqlite3, SQLiteClose>;
using sqlite3_stmt_ptr = std::unique_ptr<sqlite3_stmt, SQLiteFinalizer>;
using sqlite3_errmsg_ptr = std::unique_ptr<char, SQLiteFree>;

namespace sqlite3_cpp_detail {
#if defined(__cpp_lib_out_ptr) && __cpp_lib_out_ptr >= 202106L
using std::out_ptr;
#else
// Internal adapter for an initially empty unique_ptr with a raw pointer type.
template <class T, class D> class out_ptr {
    std::unique_ptr<T, D> &owner_;
    T *raw_ = nullptr;

  public:
    explicit out_ptr(std::unique_ptr<T, D> &owner) noexcept : owner_(owner) {}
    out_ptr(const out_ptr &) = delete;
    out_ptr &operator=(const out_ptr &) = delete;
    operator T **() noexcept { return &raw_; }
    ~out_ptr() noexcept { owner_.reset(raw_); }
};
#endif
inline bool has_nul(std::string_view s) noexcept { return s.find('\0') != std::string_view::npos; }
} // namespace sqlite3_cpp_detail

class sqlite3_error : public std::runtime_error {
    int code_;

  public:
    sqlite3_error(int rc, sqlite3 *db)
        : std::runtime_error(db ? ::sqlite3_errmsg(db) : ::sqlite3_errstr(rc)), code_(rc) {}
    [[nodiscard]] int code() const noexcept { return code_; }
};

// Database opening

[[nodiscard]] inline int sqlite3_open(const char *, std::nullptr_t) noexcept {
    return SQLITE_MISUSE;
}

[[nodiscard]] inline int sqlite3_open(const char *path, sqlite3_db_ptr *out) noexcept {
    if (!path || !out || *out)
        return SQLITE_MISUSE;
    return ::sqlite3_open(path, sqlite3_cpp_detail::out_ptr(*out));
}

[[nodiscard]] inline int sqlite3_open(const std::string &path, sqlite3_db_ptr *out) noexcept {
    if (sqlite3_cpp_detail::has_nul(path))
        return SQLITE_MISUSE;
    return sqlite3_open(path.c_str(), out);
}

[[nodiscard]] inline int sqlite3_open(std::string_view path, sqlite3_db_ptr *out) {
    if (!out || *out || sqlite3_cpp_detail::has_nul(path))
        return SQLITE_MISUSE;
    return sqlite3_open(std::string(path).c_str(), out);
}

[[nodiscard]] inline sqlite3_db_ptr sqlite3_open(std::string_view path) {
    sqlite3_db_ptr db;
    const int rc = sqlite3_open(path, &db);
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, db.get());
    return db;
}

[[nodiscard]] inline sqlite3_db_ptr sqlite3_open(const char *path) {
    sqlite3_db_ptr db;
    const int rc = sqlite3_open(path, &db);
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, db.get());
    return db;
}

[[nodiscard]] inline sqlite3_db_ptr sqlite3_open(const std::string &path) {
    sqlite3_db_ptr db;
    const int rc = sqlite3_open(path, &db);
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, db.get());
    return db;
}

[[nodiscard]] inline int sqlite3_open_v2(const char *, std::nullptr_t, int,
                                         const char * = nullptr) noexcept {
    return SQLITE_MISUSE;
}

[[nodiscard]] inline int sqlite3_open_v2(const char *path, sqlite3_db_ptr *out, int flags,
                                         const char *vfs = nullptr) noexcept {
    if (!path || !out || *out)
        return SQLITE_MISUSE;
    return ::sqlite3_open_v2(path, sqlite3_cpp_detail::out_ptr(*out), flags, vfs);
}

[[nodiscard]] inline int sqlite3_open_v2(const std::string &path, sqlite3_db_ptr *out, int flags,
                                         const char *vfs = nullptr) noexcept {
    if (sqlite3_cpp_detail::has_nul(path))
        return SQLITE_MISUSE;
    return sqlite3_open_v2(path.c_str(), out, flags, vfs);
}

[[nodiscard]] inline int sqlite3_open_v2(std::string_view path, sqlite3_db_ptr *out, int flags,
                                         const char *vfs = nullptr) {
    if (!out || *out || sqlite3_cpp_detail::has_nul(path))
        return SQLITE_MISUSE;
    return sqlite3_open_v2(std::string(path).c_str(), out, flags, vfs);
}

[[nodiscard]] inline sqlite3_db_ptr sqlite3_open_v2(std::string_view path, int flags,
                                                    const char *vfs = nullptr) {
    sqlite3_db_ptr db;
    const int rc = sqlite3_open_v2(path, &db, flags, vfs);
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, db.get());
    return db;
}

[[nodiscard]] inline sqlite3_db_ptr sqlite3_open_v2(const char *path, int flags,
                                                    const char *vfs = nullptr) {
    sqlite3_db_ptr db;
    const int rc = sqlite3_open_v2(path, &db, flags, vfs);
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, db.get());
    return db;
}

[[nodiscard]] inline sqlite3_db_ptr sqlite3_open_v2(const std::string &path, int flags,
                                                    const char *vfs = nullptr) {
    sqlite3_db_ptr db;
    const int rc = sqlite3_open_v2(path, &db, flags, vfs);
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, db.get());
    return db;
}

inline int sqlite3_close(sqlite3_db_ptr &db) noexcept {
    int rc = ::sqlite3_close(db.get());
    if (rc == SQLITE_OK)
        (void)db.release();
    return rc;
}
inline int sqlite3_close_v2(sqlite3_db_ptr &db) noexcept {
    int rc = ::sqlite3_close_v2(db.get());
    if (rc == SQLITE_OK)
        (void)db.release();
    return rc;
}

// Statement preparation

[[nodiscard]] inline int sqlite3_prepare_v2(sqlite3 *db, const char *sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    if (!db || !sql || !out || *out)
        return SQLITE_MISUSE;
    return ::sqlite3_prepare_v2(db, sql, -1, sqlite3_cpp_detail::out_ptr(*out), nullptr);
}

namespace sqlite3_cpp_detail {
inline int prepare(sqlite3 *db, std::string_view sql, sqlite3_stmt_ptr *out,
                   bool include_terminator) noexcept {
    if (!db || !out || *out)
        return SQLITE_MISUSE;
    constexpr auto max_bytes = static_cast<std::size_t>((std::numeric_limits<int>::max)());
    const std::size_t terminator_bytes = include_terminator ? 1 : 0;
    if (sql.size() > max_bytes - terminator_bytes)
        return SQLITE_TOOBIG;
    if (has_nul(sql))
        return SQLITE_MISUSE;

    const auto bytes = static_cast<int>(sql.size() + terminator_bytes);
    return ::sqlite3_prepare_v2(db, sql.empty() ? "" : sql.data(), bytes, out_ptr(*out), nullptr);
}
} // namespace sqlite3_cpp_detail

[[nodiscard]] inline int sqlite3_prepare_v2(sqlite3 *db, std::string_view sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_cpp_detail::prepare(db, sql, out, false);
}

[[nodiscard]] inline int sqlite3_prepare_v2(sqlite3 *db, const std::string &sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_cpp_detail::prepare(db, sql, out, true);
}

namespace sqlite3_cpp_detail {
template <class Sql> sqlite3_stmt_ptr prepare_or_throw(sqlite3 *db, const Sql &sql) {
    sqlite3_stmt_ptr stmt;
    const int rc = sqlite3_prepare_v2(db, sql, &stmt);
    if (rc != SQLITE_OK) {
        throw sqlite3_error(rc, rc == SQLITE_MISUSE || rc == SQLITE_TOOBIG ? nullptr : db);
    }
    return stmt; // Empty or comment-only SQL can succeed without producing a statement.
}
} // namespace sqlite3_cpp_detail

[[nodiscard]] inline int sqlite3_prepare_v2(const sqlite3_db_ptr &db, std::string_view sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_prepare_v2(db.get(), sql, out);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v2(sqlite3 *db, std::string_view sql) {
    return sqlite3_cpp_detail::prepare_or_throw(db, sql);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v2(const sqlite3_db_ptr &db,
                                                         std::string_view sql) {
    return sqlite3_prepare_v2(db.get(), sql);
}

[[nodiscard]] inline int sqlite3_prepare_v2(const sqlite3_db_ptr &db, const std::string &sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_prepare_v2(db.get(), sql, out);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v2(sqlite3 *db, const std::string &sql) {
    return sqlite3_cpp_detail::prepare_or_throw(db, sql);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v2(const sqlite3_db_ptr &db,
                                                         const std::string &sql) {
    return sqlite3_prepare_v2(db.get(), sql);
}

[[nodiscard]] inline int sqlite3_prepare_v2(const sqlite3_db_ptr &db, const char *sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_prepare_v2(db.get(), sql, out);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v2(sqlite3 *db, const char *sql) {
    return sqlite3_cpp_detail::prepare_or_throw(db, sql);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v2(const sqlite3_db_ptr &db,
                                                         const char *sql) {
    return sqlite3_prepare_v2(db.get(), sql);
}

inline int sqlite3_finalize(sqlite3_stmt_ptr &stmt) noexcept {
    return ::sqlite3_finalize(stmt.release());
}
inline int sqlite3_step(const sqlite3_stmt_ptr &stmt) noexcept {
    return ::sqlite3_step(stmt.get());
}
inline int sqlite3_reset(const sqlite3_stmt_ptr &stmt) noexcept {
    return ::sqlite3_reset(stmt.get());
}
inline int sqlite3_clear_bindings(const sqlite3_stmt_ptr &stmt) noexcept {
    return ::sqlite3_clear_bindings(stmt.get());
}
inline int sqlite3_bind_int(const sqlite3_stmt_ptr &stmt, int i, int v) noexcept {
    return ::sqlite3_bind_int(stmt.get(), i, v);
}
inline int sqlite3_bind_text(sqlite3_stmt *stmt, int i, std::string_view v) noexcept {
    return ::sqlite3_bind_text64(stmt, i, v.empty() ? "" : v.data(), v.size(), SQLITE_TRANSIENT,
                                 SQLITE_UTF8);
}
inline int sqlite3_bind_text(const sqlite3_stmt_ptr &stmt, int i, std::string_view v) noexcept {
    return sqlite3_bind_text(stmt.get(), i, v);
}
inline int sqlite3_column_int(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_column_int(stmt.get(), i);
}
inline const unsigned char *sqlite3_column_text(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_column_text(stmt.get(), i);
}
inline int sqlite3_exec(const sqlite3_db_ptr &db, const char *sql,
                        sqlite3_callback callback = nullptr, void *context = nullptr,
                        sqlite3_errmsg_ptr *errmsg = nullptr) noexcept {
    if (!db || !sql || (errmsg && *errmsg))
        return SQLITE_MISUSE;
    if (errmsg)
        return ::sqlite3_exec(db.get(), sql, callback, context,
                              sqlite3_cpp_detail::out_ptr(*errmsg));
    return ::sqlite3_exec(db.get(), sql, callback, context, nullptr);
}

inline int sqlite3_exec(const sqlite3_db_ptr &db, const std::string &sql,
                        sqlite3_callback callback = nullptr, void *context = nullptr,
                        sqlite3_errmsg_ptr *errmsg = nullptr) noexcept {
    if (sqlite3_cpp_detail::has_nul(sql))
        return SQLITE_MISUSE;
    return sqlite3_exec(db, sql.c_str(), callback, context, errmsg);
}

inline int sqlite3_exec(const sqlite3_db_ptr &db, std::string_view sql,
                        sqlite3_callback callback = nullptr, void *context = nullptr,
                        sqlite3_errmsg_ptr *errmsg = nullptr) {
    if (!db || (errmsg && *errmsg) || sqlite3_cpp_detail::has_nul(sql))
        return SQLITE_MISUSE;
    return sqlite3_exec(db, std::string(sql).c_str(), callback, context, errmsg);
}

inline const char *sqlite3_errmsg(const sqlite3_db_ptr &db) noexcept {
    return ::sqlite3_errmsg(db.get());
}
