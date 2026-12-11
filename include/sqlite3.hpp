#pragma once
#include <cstddef>
#include <limits>
#include <memory>
#include <new>
#include <optional>
#include <span>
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
struct SQLiteBlobClose {
    void operator()(sqlite3_blob *p) const noexcept { ::sqlite3_blob_close(p); }
};
struct SQLiteBackupFinish {
    void operator()(sqlite3_backup *p) const noexcept { ::sqlite3_backup_finish(p); }
};
using sqlite3_db_ptr = std::unique_ptr<sqlite3, SQLiteClose>;
using sqlite3_stmt_ptr = std::unique_ptr<sqlite3_stmt, SQLiteFinalizer>;
using sqlite3_errmsg_ptr = std::unique_ptr<char, SQLiteFree>;

using sqlite3_blob_ptr = std::unique_ptr<sqlite3_blob, SQLiteBlobClose>;
using sqlite3_backup_ptr = std::unique_ptr<sqlite3_backup, SQLiteBackupFinish>;
#if SQLITE_VERSION_NUMBER >= 3008011
struct SQLiteValueFree {
    void operator()(sqlite3_value *p) const noexcept { ::sqlite3_value_free(p); }
};
using sqlite3_value_ptr = std::unique_ptr<sqlite3_value, SQLiteValueFree>;
#endif

namespace sqlite3_cpp_detail {
// Keep the adapter identical across C++20 and C++23 translation units.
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
inline bool has_nul(std::string_view s) noexcept { return s.find('\0') != std::string_view::npos; }
// Translate only failures from making the terminated copy.
inline int terminated_copy(std::string &copy, std::string_view value) noexcept {
    try {
        copy.assign(value);
    } catch (const std::length_error &) {
        return SQLITE_TOOBIG;
    } catch (const std::bad_alloc &) {
        return SQLITE_NOMEM;
    }
    return SQLITE_OK;
}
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

[[nodiscard]] inline int sqlite3_open(std::string_view path, sqlite3_db_ptr *out) noexcept {
    if (!out || *out || sqlite3_cpp_detail::has_nul(path))
        return SQLITE_MISUSE;
    std::string copy;
    const int rc = sqlite3_cpp_detail::terminated_copy(copy, path);
    return rc == SQLITE_OK ? sqlite3_open(copy.c_str(), out) : rc;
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
                                         const char *vfs = nullptr) noexcept {
    if (!out || *out || sqlite3_cpp_detail::has_nul(path))
        return SQLITE_MISUSE;
    std::string copy;
    const int rc = sqlite3_cpp_detail::terminated_copy(copy, path);
    return rc == SQLITE_OK ? sqlite3_open_v2(copy.c_str(), out, flags, vfs) : rc;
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

[[nodiscard]] inline int sqlite3_prepare_v2(sqlite3 *db, const char *sql, int bytes,
                                            sqlite3_stmt_ptr *out, const char **tail) noexcept {
    if (!db || !sql || !out || *out)
        return SQLITE_MISUSE;
    return ::sqlite3_prepare_v2(db, sql, bytes, sqlite3_cpp_detail::out_ptr(*out), tail);
}

[[nodiscard]] inline int sqlite3_prepare_v2(sqlite3 *db, const char *sql, int bytes,
                                            std::nullptr_t, const char **tail) noexcept {
    return sqlite3_prepare_v2(db, sql, bytes, static_cast<sqlite3_stmt_ptr *>(nullptr), tail);
}

[[nodiscard]] inline int sqlite3_prepare_v2(const sqlite3_db_ptr &db, const char *sql,
                                            int bytes, sqlite3_stmt_ptr *out,
                                            const char **tail) noexcept {
    return sqlite3_prepare_v2(db.get(), sql, bytes, out, tail);
}

[[nodiscard]] inline int sqlite3_prepare_v2(sqlite3 *db, const char *sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_prepare_v2(db, sql, -1, out, nullptr);
}

#if SQLITE_VERSION_NUMBER >= 3020000
[[nodiscard]] inline int sqlite3_prepare_v3(sqlite3 *db, const char *sql, int bytes,
                                            unsigned int flags, sqlite3_stmt_ptr *out,
                                            const char **tail) noexcept {
    if (!db || !sql || !out || *out)
        return SQLITE_MISUSE;
    return ::sqlite3_prepare_v3(db, sql, bytes, flags, sqlite3_cpp_detail::out_ptr(*out), tail);
}

[[nodiscard]] inline int sqlite3_prepare_v3(sqlite3 *db, const char *sql, int bytes,
                                            unsigned int flags, std::nullptr_t,
                                            const char **tail) noexcept {
    return sqlite3_prepare_v3(db, sql, bytes, flags, static_cast<sqlite3_stmt_ptr *>(nullptr),
                              tail);
}

[[nodiscard]] inline int sqlite3_prepare_v3(const sqlite3_db_ptr &db, const char *sql,
                                            int bytes, unsigned int flags, sqlite3_stmt_ptr *out,
                                            const char **tail) noexcept {
    return sqlite3_prepare_v3(db.get(), sql, bytes, flags, out, tail);
}
#endif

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
inline int sqlite3_bind_text(sqlite3_stmt *stmt, int i, const char *text) noexcept {
    return ::sqlite3_bind_text(stmt, i, text, -1, SQLITE_TRANSIENT);
}
inline int sqlite3_bind_text(const sqlite3_stmt_ptr &stmt, int i, const char *text) noexcept {
    return sqlite3_bind_text(stmt.get(), i, text);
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
    if (!db || (errmsg && *errmsg))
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
                        sqlite3_errmsg_ptr *errmsg = nullptr) noexcept {
    if (!db || (errmsg && *errmsg) || sqlite3_cpp_detail::has_nul(sql))
        return SQLITE_MISUSE;
    std::string copy;
    const int rc = sqlite3_cpp_detail::terminated_copy(copy, sql);
    return rc == SQLITE_OK ? sqlite3_exec(db, copy.c_str(), callback, context, errmsg) : rc;
}

inline const char *sqlite3_errmsg(const sqlite3_db_ptr &db) noexcept {
    return ::sqlite3_errmsg(db.get());
}

inline int sqlite3_bind_int64(const sqlite3_stmt_ptr &stmt, int i, sqlite3_int64 value) noexcept {
    return ::sqlite3_bind_int64(stmt.get(), i, value);
}

inline int sqlite3_bind_double(const sqlite3_stmt_ptr &stmt, int i, double value) noexcept {
    return ::sqlite3_bind_double(stmt.get(), i, value);
}

inline int sqlite3_bind_null(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_bind_null(stmt.get(), i);
}

inline int sqlite3_bind_blob(const sqlite3_stmt_ptr &stmt, int i, const void *data, int bytes,
                             sqlite3_destructor_type destroy) noexcept {
    return ::sqlite3_bind_blob(stmt.get(), i, data, bytes, destroy);
}

inline int sqlite3_bind_text(const sqlite3_stmt_ptr &stmt, int i, const char *data, int bytes,
                             sqlite3_destructor_type destroy) noexcept {
    return ::sqlite3_bind_text(stmt.get(), i, data, bytes, destroy);
}

inline int sqlite3_bind_zeroblob(const sqlite3_stmt_ptr &stmt, int i, int bytes) noexcept {
    return ::sqlite3_bind_zeroblob(stmt.get(), i, bytes);
}

inline sqlite3_int64 sqlite3_column_int64(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_column_int64(stmt.get(), i);
}

inline double sqlite3_column_double(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_column_double(stmt.get(), i);
}

inline const void *sqlite3_column_blob(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_column_blob(stmt.get(), i);
}

inline int sqlite3_column_bytes(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_column_bytes(stmt.get(), i);
}

inline int sqlite3_column_type(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_column_type(stmt.get(), i);
}

inline int sqlite3_stmt_readonly(const sqlite3_stmt_ptr &stmt) noexcept {
    return ::sqlite3_stmt_readonly(stmt.get());
}

inline int sqlite3_stmt_status(const sqlite3_stmt_ptr &stmt, int op, int reset) noexcept {
    return ::sqlite3_stmt_status(stmt.get(), op, reset);
}

inline int sqlite3_bind_parameter_index(const sqlite3_stmt_ptr &stmt, const char *name) noexcept {
    return ::sqlite3_bind_parameter_index(stmt.get(), name);
}

inline int sqlite3_bind_parameter_count(const sqlite3_stmt_ptr &stmt) noexcept {
    return ::sqlite3_bind_parameter_count(stmt.get());
}

inline const char *sqlite3_bind_parameter_name(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return ::sqlite3_bind_parameter_name(stmt.get(), i);
}

inline int sqlite3_changes(const sqlite3_db_ptr &db) noexcept {
    return ::sqlite3_changes(db.get());
}

inline sqlite3_int64 sqlite3_last_insert_rowid(const sqlite3_db_ptr &db) noexcept {
    return ::sqlite3_last_insert_rowid(db.get());
}

inline int sqlite3_busy_timeout(const sqlite3_db_ptr &db, int milliseconds) noexcept {
    return ::sqlite3_busy_timeout(db.get(), milliseconds);
}

inline void sqlite3_interrupt(const sqlite3_db_ptr &db) noexcept {
    ::sqlite3_interrupt(db.get());
}

inline int sqlite3_errcode(const sqlite3_db_ptr &db) noexcept {
    return ::sqlite3_errcode(db.get());
}

inline int sqlite3_extended_errcode(const sqlite3_db_ptr &db) noexcept {
    return ::sqlite3_extended_errcode(db.get());
}

inline int sqlite3_extended_result_codes(const sqlite3_db_ptr &db, int enable) noexcept {
    return ::sqlite3_extended_result_codes(db.get(), enable);
}

// Views borrow the current row. Stepping, resetting, finalizing, or converting
// the same column to a different representation can invalidate them.
inline std::string_view sqlite3_column_string_view(sqlite3_stmt *stmt, int i) noexcept {
    const auto *text = ::sqlite3_column_text(stmt, i);
    if (!text)
        return {};
    return {reinterpret_cast<const char *>(text),
            static_cast<std::size_t>(::sqlite3_column_bytes(stmt, i))};
}

inline std::string sqlite3_column_string(sqlite3_stmt *stmt, int i) {
    return std::string(sqlite3_column_string_view(stmt, i));
}

inline std::optional<std::string> sqlite3_column_optional_string(sqlite3_stmt *stmt, int i) {
    if (::sqlite3_column_type(stmt, i) == SQLITE_NULL)
        return std::nullopt;
    const auto text = sqlite3_column_string_view(stmt, i);
    if (!text.data())
        throw std::bad_alloc();
    return std::string(text);
}

inline std::optional<std::span<const std::byte>>
sqlite3_column_blob_view(sqlite3_stmt *stmt, int i) {
    if (::sqlite3_column_type(stmt, i) == SQLITE_NULL)
        return std::nullopt;
    const auto *data = static_cast<const std::byte *>(::sqlite3_column_blob(stmt, i));
    if (!data) {
        if (::sqlite3_errcode(::sqlite3_db_handle(stmt)) == SQLITE_NOMEM)
            throw std::bad_alloc();
        return std::span<const std::byte>{};
    }
    return std::span<const std::byte>{data,
                                      static_cast<std::size_t>(::sqlite3_column_bytes(stmt, i))};
}

inline std::string_view sqlite3_column_string_view(const sqlite3_stmt_ptr &stmt, int i) noexcept {
    return sqlite3_column_string_view(stmt.get(), i);
}

inline std::string sqlite3_column_string(const sqlite3_stmt_ptr &stmt, int i) {
    return sqlite3_column_string(stmt.get(), i);
}

inline std::optional<std::string> sqlite3_column_optional_string(const sqlite3_stmt_ptr &stmt,
                                                                int i) {
    return sqlite3_column_optional_string(stmt.get(), i);
}

inline std::optional<std::span<const std::byte>>
sqlite3_column_blob_view(const sqlite3_stmt_ptr &stmt, int i) {
    return sqlite3_column_blob_view(stmt.get(), i);
}
