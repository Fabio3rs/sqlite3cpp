module;

#include "sqlite3.hpp"

export module sqlite3;

export {
    using ::sqlite3;
    using ::sqlite3_bind_int;
    using ::sqlite3_bind_text;
    using ::sqlite3_bind_text64;
    using ::sqlite3_callback;
    using ::sqlite3_clear_bindings;
    using ::sqlite3_close;
    using ::sqlite3_close_v2;
    using ::sqlite3_column_int;
    using ::sqlite3_column_text;
    using ::sqlite3_db_ptr;
    using ::sqlite3_errmsg;
    using ::sqlite3_errmsg_ptr;
    using ::sqlite3_error;
    using ::sqlite3_errstr;
    using ::sqlite3_exec;
    using ::sqlite3_finalize;
    using ::sqlite3_free;
    using ::sqlite3_int64;
    using ::sqlite3_open;
    using ::sqlite3_open_v2;
    using ::sqlite3_prepare_v2;
    using ::sqlite3_reset;
    using ::sqlite3_step;
    using ::sqlite3_stmt;
    using ::sqlite3_stmt_ptr;
    using ::sqlite3_uint64;
    using ::SQLiteClose;
    using ::SQLiteFinalizer;
    using ::SQLiteFree;
}

// Capture macro values before declaring constants visible to importers.
namespace sqlite3_cpp_detail {
inline constexpr int ok = SQLITE_OK;
inline constexpr int row = SQLITE_ROW;
inline constexpr int done = SQLITE_DONE;
inline constexpr int busy = SQLITE_BUSY;
inline constexpr int misuse = SQLITE_MISUSE;
inline constexpr int toobig = SQLITE_TOOBIG;
inline constexpr int open_readwrite = SQLITE_OPEN_READWRITE;
inline constexpr int open_create = SQLITE_OPEN_CREATE;
inline constexpr int open_readonly = SQLITE_OPEN_READONLY;
} // namespace sqlite3_cpp_detail

#undef SQLITE_OK
#undef SQLITE_ROW
#undef SQLITE_DONE
#undef SQLITE_BUSY
#undef SQLITE_MISUSE
#undef SQLITE_TOOBIG
#undef SQLITE_OPEN_READWRITE
#undef SQLITE_OPEN_CREATE
#undef SQLITE_OPEN_READONLY

export inline constexpr int SQLITE_OK = sqlite3_cpp_detail::ok;
export inline constexpr int SQLITE_ROW = sqlite3_cpp_detail::row;
export inline constexpr int SQLITE_DONE = sqlite3_cpp_detail::done;
export inline constexpr int SQLITE_BUSY = sqlite3_cpp_detail::busy;
export inline constexpr int SQLITE_MISUSE = sqlite3_cpp_detail::misuse;
export inline constexpr int SQLITE_TOOBIG = sqlite3_cpp_detail::toobig;
export inline constexpr int SQLITE_OPEN_READWRITE = sqlite3_cpp_detail::open_readwrite;
export inline constexpr int SQLITE_OPEN_CREATE = sqlite3_cpp_detail::open_create;
export inline constexpr int SQLITE_OPEN_READONLY = sqlite3_cpp_detail::open_readonly;
