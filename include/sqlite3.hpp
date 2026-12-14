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
#include <type_traits>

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

enum class sqlite3_transaction_mode { deferred, immediate, exclusive };

class [[nodiscard]] sqlite3_transaction {
    sqlite3 *db_ = nullptr;

    void finish(const char *sql) {
        if (!db_)
            return;
        if (!::sqlite3_get_autocommit(db_)) {
            const int rc = ::sqlite3_exec(db_, sql, nullptr, nullptr, nullptr);
            if (rc != SQLITE_OK)
                throw sqlite3_error(rc, db_);
        } else {
            db_ = nullptr;
            throw sqlite3_error(SQLITE_ERROR, nullptr);
        }
        db_ = nullptr;
    }

  public:
    explicit sqlite3_transaction(
        sqlite3 *db, sqlite3_transaction_mode mode = sqlite3_transaction_mode::deferred) {
        const char *sql = nullptr;
        switch (mode) {
        case sqlite3_transaction_mode::deferred: sql = "BEGIN DEFERRED"; break;
        case sqlite3_transaction_mode::immediate: sql = "BEGIN IMMEDIATE"; break;
        case sqlite3_transaction_mode::exclusive: sql = "BEGIN EXCLUSIVE"; break;
        }
        if (!db || !sql)
            throw sqlite3_error(SQLITE_MISUSE, nullptr);
        const int rc = ::sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
        if (rc != SQLITE_OK)
            throw sqlite3_error(rc, db);
        db_ = db;
    }

    explicit sqlite3_transaction(
        const sqlite3_db_ptr &db, sqlite3_transaction_mode mode = sqlite3_transaction_mode::deferred)
        : sqlite3_transaction(db.get(), mode) {}

    sqlite3_transaction(
        const sqlite3_db_ptr &&, sqlite3_transaction_mode = sqlite3_transaction_mode::deferred) = delete;
    sqlite3_transaction(const sqlite3_transaction &) = delete;
    sqlite3_transaction &operator=(const sqlite3_transaction &) = delete;

    ~sqlite3_transaction() noexcept {
        if (db_ && !::sqlite3_get_autocommit(db_))
            ::sqlite3_exec(db_, "ROLLBACK", nullptr, nullptr, nullptr);
    }

    void commit() { finish("COMMIT"); }
    void rollback() { finish("ROLLBACK"); }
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
inline int prepare_v2_without_tail(sqlite3 *db, const char *sql, int bytes,
                                   sqlite3_stmt **out) noexcept {
    return ::sqlite3_prepare_v2(db, sql, bytes, out, nullptr);
}

inline int prepare(sqlite3 *db, std::string_view sql, sqlite3_stmt_ptr *out,
                   bool include_terminator, auto prepare_statement) noexcept {
    if (!db || !out || *out)
        return SQLITE_MISUSE;
    constexpr auto max_bytes = static_cast<std::size_t>((std::numeric_limits<int>::max)());
    const std::size_t terminator_bytes = include_terminator ? 1 : 0;
    if (sql.size() > max_bytes - terminator_bytes)
        return SQLITE_TOOBIG;
    if (has_nul(sql))
        return SQLITE_MISUSE;

    const auto bytes = static_cast<int>(sql.size() + terminator_bytes);
    return prepare_statement(db, sql.empty() ? "" : sql.data(), bytes, out_ptr(*out));
}
} // namespace sqlite3_cpp_detail

[[nodiscard]] inline int sqlite3_prepare_v2(sqlite3 *db, std::string_view sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_cpp_detail::prepare(db, sql, out, false, sqlite3_cpp_detail::prepare_v2_without_tail);
}

[[nodiscard]] inline int sqlite3_prepare_v2(sqlite3 *db, const std::string &sql,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_cpp_detail::prepare(db, sql, out, true, sqlite3_cpp_detail::prepare_v2_without_tail);
}

namespace sqlite3_cpp_detail {
template <class Prepare> sqlite3_stmt_ptr prepare_or_throw(sqlite3 *db, Prepare prepare) {
    sqlite3_stmt_ptr stmt;
    const int rc = prepare(&stmt);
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
    return sqlite3_cpp_detail::prepare_or_throw(db, [&](sqlite3_stmt_ptr *out) {
        return sqlite3_prepare_v2(db, sql, out);
    });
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
    return sqlite3_cpp_detail::prepare_or_throw(db, [&](sqlite3_stmt_ptr *out) {
        return sqlite3_prepare_v2(db, sql, out);
    });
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
    return sqlite3_cpp_detail::prepare_or_throw(db, [&](sqlite3_stmt_ptr *out) {
        return sqlite3_prepare_v2(db, sql, out);
    });
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v2(const sqlite3_db_ptr &db,
                                                         const char *sql) {
    return sqlite3_prepare_v2(db.get(), sql);
}

#if SQLITE_VERSION_NUMBER >= 3020000
[[nodiscard]] inline int sqlite3_prepare_v3(sqlite3 *db, const char *sql, unsigned int flags,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_prepare_v3(db, sql, -1, flags, out, nullptr);
}

[[nodiscard]] inline int sqlite3_prepare_v3(sqlite3 *db, std::string_view sql, unsigned int flags,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_cpp_detail::prepare(db, sql, out, false,
        [flags](sqlite3 *handle, const char *text, int bytes, sqlite3_stmt **stmt) {
            return ::sqlite3_prepare_v3(handle, text, bytes, flags, stmt, nullptr);
        });
}

[[nodiscard]] inline int sqlite3_prepare_v3(sqlite3 *db, const std::string &sql, unsigned int flags,
                                            sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_cpp_detail::prepare(db, sql, out, true,
        [flags](sqlite3 *handle, const char *text, int bytes, sqlite3_stmt **stmt) {
            return ::sqlite3_prepare_v3(handle, text, bytes, flags, stmt, nullptr);
        });
}

[[nodiscard]] inline int sqlite3_prepare_v3(const sqlite3_db_ptr &db, const char *sql,
                                            unsigned int flags, sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_prepare_v3(db.get(), sql, flags, out);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v3(sqlite3 *db, const char *sql,
                                                        unsigned int flags) {
    return sqlite3_cpp_detail::prepare_or_throw(db, [&](sqlite3_stmt_ptr *out) {
        return sqlite3_prepare_v3(db, sql, flags, out);
    });
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v3(const sqlite3_db_ptr &db, const char *sql,
                                                        unsigned int flags) {
    return sqlite3_prepare_v3(db.get(), sql, flags);
}

[[nodiscard]] inline int sqlite3_prepare_v3(const sqlite3_db_ptr &db, std::string_view sql,
                                            unsigned int flags, sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_prepare_v3(db.get(), sql, flags, out);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v3(sqlite3 *db, std::string_view sql,
                                                        unsigned int flags) {
    return sqlite3_cpp_detail::prepare_or_throw(db, [&](sqlite3_stmt_ptr *out) {
        return sqlite3_prepare_v3(db, sql, flags, out);
    });
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v3(const sqlite3_db_ptr &db, std::string_view sql,
                                                        unsigned int flags) {
    return sqlite3_prepare_v3(db.get(), sql, flags);
}

[[nodiscard]] inline int sqlite3_prepare_v3(const sqlite3_db_ptr &db, const std::string &sql,
                                            unsigned int flags, sqlite3_stmt_ptr *out) noexcept {
    return sqlite3_prepare_v3(db.get(), sql, flags, out);
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v3(sqlite3 *db, const std::string &sql,
                                                        unsigned int flags) {
    return sqlite3_cpp_detail::prepare_or_throw(db, [&](sqlite3_stmt_ptr *out) {
        return sqlite3_prepare_v3(db, sql, flags, out);
    });
}

[[nodiscard]] inline sqlite3_stmt_ptr sqlite3_prepare_v3(const sqlite3_db_ptr &db, const std::string &sql,
                                                        unsigned int flags) {
    return sqlite3_prepare_v3(db.get(), sql, flags);
}
#endif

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
inline int sqlite3_bind_text(sqlite3_stmt *stmt, int i, const char *text,
                             sqlite3_destructor_type destroy) noexcept {
    return ::sqlite3_bind_text(stmt, i, text, -1, destroy);
}
inline int sqlite3_bind_text(const sqlite3_stmt_ptr &stmt, int i, const char *text,
                             sqlite3_destructor_type destroy) noexcept {
    return sqlite3_bind_text(stmt.get(), i, text, destroy);
}
inline int sqlite3_bind_text(sqlite3_stmt *stmt, int i, std::string_view text,
                             sqlite3_destructor_type destroy) noexcept {
    if (!text.data())
        return ::sqlite3_bind_text64(stmt, i, "", 0, SQLITE_STATIC, SQLITE_UTF8);
    return ::sqlite3_bind_text64(stmt, i, text.data(), text.size(), destroy, SQLITE_UTF8);
}
inline int sqlite3_bind_text(const sqlite3_stmt_ptr &stmt, int i, std::string_view text,
                             sqlite3_destructor_type destroy) noexcept {
    return sqlite3_bind_text(stmt.get(), i, text, destroy);
}
inline int sqlite3_bind_text(sqlite3_stmt *stmt, int i, const char *text) noexcept {
    return sqlite3_bind_text(stmt, i, text, SQLITE_TRANSIENT);
}
inline int sqlite3_bind_text(const sqlite3_stmt_ptr &stmt, int i, const char *text) noexcept {
    return sqlite3_bind_text(stmt.get(), i, text);
}
inline int sqlite3_bind_text(sqlite3_stmt *stmt, int i, std::string_view text) noexcept {
    return sqlite3_bind_text(stmt, i, text, SQLITE_TRANSIENT);
}
inline int sqlite3_bind_text(const sqlite3_stmt_ptr &stmt, int i, std::string_view text) noexcept {
    return sqlite3_bind_text(stmt.get(), i, text);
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

template <class T, std::size_t Extent>
    requires (!std::is_volatile_v<T> && std::is_trivially_copyable_v<T>)
inline int sqlite3_bind_blob(sqlite3_stmt *stmt, int i, std::span<T, Extent> data) noexcept {
    if (data.empty())
        return ::sqlite3_bind_zeroblob(stmt, i, 0);
    return ::sqlite3_bind_blob64(stmt, i, data.data(), data.size_bytes(), SQLITE_TRANSIENT);
}

template <class T, std::size_t Extent>
    requires (!std::is_volatile_v<T> && std::is_trivially_copyable_v<T>)
inline int sqlite3_bind_blob(const sqlite3_stmt_ptr &stmt, int i,
                             std::span<T, Extent> data) noexcept {
    return sqlite3_bind_blob(stmt.get(), i, data);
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

inline int sqlite3_bind_parameter_index(sqlite3_stmt *stmt, std::string_view name) noexcept {
    if (sqlite3_cpp_detail::has_nul(name))
        return 0;
    std::string copy;
    if (sqlite3_cpp_detail::terminated_copy(copy, name) != SQLITE_OK)
        return 0;
    return ::sqlite3_bind_parameter_index(stmt, copy.c_str());
}

inline int sqlite3_bind_parameter_index(const sqlite3_stmt_ptr &stmt,
                                        std::string_view name) noexcept {
    return sqlite3_bind_parameter_index(stmt.get(), name);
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
[[nodiscard]] inline int sqlite3_column_string_view(sqlite3_stmt *stmt, int i,
                                                    std::string_view &out) noexcept {
    out = {};
    if (::sqlite3_column_type(stmt, i) == SQLITE_NULL)
        return SQLITE_OK;
    const auto *text = ::sqlite3_column_text(stmt, i);
    if (!text)
        return ::sqlite3_errcode(::sqlite3_db_handle(stmt));
    out = {reinterpret_cast<const char *>(text),
           static_cast<std::size_t>(::sqlite3_column_bytes(stmt, i))};
    return SQLITE_OK;
}

inline std::string_view sqlite3_column_string_view(sqlite3_stmt *stmt, int i) noexcept {
    std::string_view text;
    (void)sqlite3_column_string_view(stmt, i, text);
    return text;
}

inline std::string sqlite3_column_string(sqlite3_stmt *stmt, int i) {
    std::string_view text;
    const int rc = sqlite3_column_string_view(stmt, i, text);
    if (rc == SQLITE_NOMEM)
        throw std::bad_alloc();
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, ::sqlite3_db_handle(stmt));
    return std::string(text);
}

inline std::optional<std::string> sqlite3_column_optional_string(sqlite3_stmt *stmt, int i) {
    if (::sqlite3_column_type(stmt, i) == SQLITE_NULL)
        return std::nullopt;
    return sqlite3_column_string(stmt, i);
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

[[nodiscard]] inline int sqlite3_column_string_view(const sqlite3_stmt_ptr &stmt, int i,
                                                    std::string_view &out) noexcept {
    return sqlite3_column_string_view(stmt.get(), i, out);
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

// Incremental BLOB I/O

[[nodiscard]] inline int sqlite3_blob_open(sqlite3 *db, const char *schema, const char *table,
                                          const char *column, sqlite3_int64 rowid, int flags,
                                          sqlite3_blob_ptr *out) noexcept {
    if (!db || !schema || !table || !column || !out || *out)
        return SQLITE_MISUSE;
    return ::sqlite3_blob_open(db, schema, table, column, rowid, flags,
                              sqlite3_cpp_detail::out_ptr(*out));
}
[[nodiscard]] inline int sqlite3_blob_open(sqlite3 *db, const char *schema, const char *table,
                                          const char *column, sqlite3_int64 rowid, int flags,
                                          std::nullptr_t) noexcept {
    return sqlite3_blob_open(db, schema, table, column, rowid, flags,
                             static_cast<sqlite3_blob_ptr *>(nullptr));
}
[[nodiscard]] inline int sqlite3_blob_open(const sqlite3_db_ptr &db, const char *schema,
                                          const char *table, const char *column,
                                          sqlite3_int64 rowid, int flags,
                                          sqlite3_blob_ptr *out) noexcept {
    return sqlite3_blob_open(db.get(), schema, table, column, rowid, flags, out);
}
[[nodiscard]] inline sqlite3_blob_ptr sqlite3_blob_open(const sqlite3_db_ptr &db, const char *schema,
                                                       const char *table, const char *column,
                                                       sqlite3_int64 rowid, int flags) {
    sqlite3_blob_ptr blob;
    const int rc = sqlite3_blob_open(db, schema, table, column, rowid, flags, &blob);
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, rc == SQLITE_MISUSE ? nullptr : db.get());
    return blob;
}
inline int sqlite3_blob_close(sqlite3_blob_ptr &blob) noexcept {
    return ::sqlite3_blob_close(blob.release());
}

// Online backups

[[nodiscard]] inline int sqlite3_backup_init(sqlite3 *destination,
                                             const char *destination_schema, sqlite3 *source,
                                             const char *source_schema,
                                             sqlite3_backup_ptr *out) noexcept {
    if (!destination || !source || !destination_schema || !source_schema || !out || *out)
        return SQLITE_MISUSE;
    out->reset(::sqlite3_backup_init(destination, destination_schema, source, source_schema));
    return *out ? SQLITE_OK : ::sqlite3_errcode(destination);
}
[[nodiscard]] inline int sqlite3_backup_init(const sqlite3_db_ptr &destination,
                                             const char *destination_schema,
                                             const sqlite3_db_ptr &source,
                                             const char *source_schema,
                                             sqlite3_backup_ptr *out) noexcept {
    return sqlite3_backup_init(destination.get(), destination_schema, source.get(), source_schema,
                               out);
}
[[nodiscard]] inline sqlite3_backup_ptr sqlite3_backup_init(const sqlite3_db_ptr &destination,
                                                            const char *destination_schema,
                                                            const sqlite3_db_ptr &source,
                                                            const char *source_schema) {
    sqlite3_backup_ptr backup;
    const int rc = sqlite3_backup_init(destination, destination_schema, source, source_schema,
                                       &backup);
    if (rc != SQLITE_OK)
        throw sqlite3_error(rc, rc == SQLITE_MISUSE ? nullptr : destination.get());
    return backup;
}
inline int sqlite3_backup_finish(sqlite3_backup_ptr &backup) noexcept {
    return ::sqlite3_backup_finish(backup.release());
}

#if SQLITE_VERSION_NUMBER >= 3008011
inline int sqlite3_bind_value(const sqlite3_stmt_ptr &stmt, int i,
                              const sqlite3_value_ptr &value) noexcept {
    return ::sqlite3_bind_value(stmt.get(), i, value.get());
}
// Duplication is also valid for SQL NULL values returned by sqlite3_column_value.
[[nodiscard]] inline sqlite3_value_ptr sqlite3_value_dup_owned(const sqlite3_value *value) {
    if (!value)
        return {};
    sqlite3_value_ptr copy{::sqlite3_value_dup(value)};
    if (!copy)
        throw std::bad_alloc();
    return copy;
}
[[nodiscard]] inline sqlite3_value_ptr sqlite3_value_dup_owned(const sqlite3_value_ptr &value) {
    return sqlite3_value_dup_owned(value.get());
}
inline void sqlite3_value_free(sqlite3_value_ptr &value) noexcept {
    value.reset();
}
#endif

// BEGIN GENERATED FORWARDERS
inline int sqlite3_column_count(const sqlite3_stmt_ptr &handle) noexcept {
    return ::sqlite3_column_count(handle.get());
}

inline const char *sqlite3_column_name(const sqlite3_stmt_ptr &handle, int i) noexcept {
    return ::sqlite3_column_name(handle.get(), i);
}

inline sqlite3_value *sqlite3_column_value(const sqlite3_stmt_ptr &handle, int i) noexcept {
    return ::sqlite3_column_value(handle.get(), i);
}

inline int sqlite3_bind_value(const sqlite3_stmt_ptr &handle, int i, const sqlite3_value *value) noexcept {
    return ::sqlite3_bind_value(handle.get(), i, value);
}

inline int sqlite3_limit(const sqlite3_db_ptr &handle, int id, int value) noexcept {
    return ::sqlite3_limit(handle.get(), id, value);
}

inline int sqlite3_blob_reopen(const sqlite3_blob_ptr &handle, sqlite3_int64 rowid) noexcept {
    return ::sqlite3_blob_reopen(handle.get(), rowid);
}

inline int sqlite3_blob_bytes(const sqlite3_blob_ptr &handle) noexcept {
    return ::sqlite3_blob_bytes(handle.get());
}

inline int sqlite3_blob_read(const sqlite3_blob_ptr &handle, void *data, int bytes, int offset) noexcept {
    return ::sqlite3_blob_read(handle.get(), data, bytes, offset);
}

inline int sqlite3_blob_write(const sqlite3_blob_ptr &handle, const void *data, int bytes, int offset) noexcept {
    return ::sqlite3_blob_write(handle.get(), data, bytes, offset);
}

inline int sqlite3_backup_step(const sqlite3_backup_ptr &handle, int pages) noexcept {
    return ::sqlite3_backup_step(handle.get(), pages);
}

inline int sqlite3_backup_remaining(const sqlite3_backup_ptr &handle) noexcept {
    return ::sqlite3_backup_remaining(handle.get());
}

inline int sqlite3_backup_pagecount(const sqlite3_backup_ptr &handle) noexcept {
    return ::sqlite3_backup_pagecount(handle.get());
}

#if SQLITE_VERSION_NUMBER >= 3008011
inline const void *sqlite3_value_blob(const sqlite3_value_ptr &handle) noexcept {
    return ::sqlite3_value_blob(handle.get());
}

inline int sqlite3_value_bytes(const sqlite3_value_ptr &handle) noexcept {
    return ::sqlite3_value_bytes(handle.get());
}

inline double sqlite3_value_double(const sqlite3_value_ptr &handle) noexcept {
    return ::sqlite3_value_double(handle.get());
}

inline int sqlite3_value_int(const sqlite3_value_ptr &handle) noexcept {
    return ::sqlite3_value_int(handle.get());
}

inline sqlite3_int64 sqlite3_value_int64(const sqlite3_value_ptr &handle) noexcept {
    return ::sqlite3_value_int64(handle.get());
}

inline int sqlite3_value_numeric_type(const sqlite3_value_ptr &handle) noexcept {
    return ::sqlite3_value_numeric_type(handle.get());
}

inline const unsigned char *sqlite3_value_text(const sqlite3_value_ptr &handle) noexcept {
    return ::sqlite3_value_text(handle.get());
}

inline int sqlite3_value_type(const sqlite3_value_ptr &handle) noexcept {
    return ::sqlite3_value_type(handle.get());
}

#endif
// END GENERATED FORWARDERS
