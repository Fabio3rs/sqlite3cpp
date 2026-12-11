module;

#include "sqlite3.hpp"

export module sqlite3;

export {
    using ::SQLiteBackupFinish;
    using ::SQLiteBlobClose;
    using ::SQLiteClose;
    using ::SQLiteFinalizer;
    using ::SQLiteFree;
    using ::sqlite3;
    using ::sqlite3_backup;
    using ::sqlite3_backup_finish;
    using ::sqlite3_backup_init;
    using ::sqlite3_backup_ptr;
    using ::sqlite3_bind_blob;
    using ::sqlite3_bind_double;
    using ::sqlite3_bind_int;
    using ::sqlite3_bind_int64;
    using ::sqlite3_bind_null;
    using ::sqlite3_bind_parameter_count;
    using ::sqlite3_bind_parameter_index;
    using ::sqlite3_bind_parameter_name;
    using ::sqlite3_bind_text;
    using ::sqlite3_bind_text64;
    using ::sqlite3_bind_zeroblob;
    using ::sqlite3_blob;
    using ::sqlite3_blob_close;
    using ::sqlite3_blob_open;
    using ::sqlite3_blob_ptr;
    using ::sqlite3_busy_timeout;
    using ::sqlite3_callback;
    using ::sqlite3_changes;
    using ::sqlite3_clear_bindings;
    using ::sqlite3_close;
    using ::sqlite3_close_v2;
    using ::sqlite3_column_blob;
    using ::sqlite3_column_blob_view;
    using ::sqlite3_column_bytes;
    using ::sqlite3_column_double;
    using ::sqlite3_column_int;
    using ::sqlite3_column_int64;
    using ::sqlite3_column_optional_string;
    using ::sqlite3_column_string;
    using ::sqlite3_column_string_view;
    using ::sqlite3_column_text;
    using ::sqlite3_column_type;
    using ::sqlite3_db_ptr;
    using ::sqlite3_destructor_type;
    using ::sqlite3_errcode;
    using ::sqlite3_errmsg;
    using ::sqlite3_errmsg_ptr;
    using ::sqlite3_error;
    using ::sqlite3_errstr;
    using ::sqlite3_exec;
    using ::sqlite3_extended_errcode;
    using ::sqlite3_extended_result_codes;
    using ::sqlite3_finalize;
    using ::sqlite3_free;
    using ::sqlite3_int64;
    using ::sqlite3_interrupt;
    using ::sqlite3_last_insert_rowid;
    using ::sqlite3_open;
    using ::sqlite3_open_v2;
    using ::sqlite3_prepare_v2;
    using ::sqlite3_reset;
    using ::sqlite3_step;
    using ::sqlite3_stmt;
    using ::sqlite3_stmt_ptr;
    using ::sqlite3_stmt_readonly;
    using ::sqlite3_stmt_status;
    using ::sqlite3_uint64;
    using ::sqlite3_value;
#if SQLITE_VERSION_NUMBER >= 3008011
    using ::SQLiteValueFree;
    using ::sqlite3_value_dup;
    using ::sqlite3_value_free;
    using ::sqlite3_value_ptr;
#endif
#if SQLITE_VERSION_NUMBER >= 3020000
    using ::sqlite3_prepare_v3;
#endif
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
inline constexpr int null_code = SQLITE_NULL;
inline constexpr int integer_code = SQLITE_INTEGER;
inline constexpr int float_code = SQLITE_FLOAT;
inline constexpr int text_code = SQLITE_TEXT;
inline constexpr int blob_code = SQLITE_BLOB;
inline constexpr int nomem_code = SQLITE_NOMEM;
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
#undef SQLITE_NULL
#undef SQLITE_INTEGER
#undef SQLITE_FLOAT
#undef SQLITE_TEXT
#undef SQLITE_BLOB
#undef SQLITE_NOMEM

export inline constexpr int SQLITE_OK = sqlite3_cpp_detail::ok;
export inline constexpr int SQLITE_ROW = sqlite3_cpp_detail::row;
export inline constexpr int SQLITE_DONE = sqlite3_cpp_detail::done;
export inline constexpr int SQLITE_BUSY = sqlite3_cpp_detail::busy;
export inline constexpr int SQLITE_MISUSE = sqlite3_cpp_detail::misuse;
export inline constexpr int SQLITE_TOOBIG = sqlite3_cpp_detail::toobig;
export inline constexpr int SQLITE_OPEN_READWRITE = sqlite3_cpp_detail::open_readwrite;
export inline constexpr int SQLITE_OPEN_CREATE = sqlite3_cpp_detail::open_create;
export inline constexpr int SQLITE_OPEN_READONLY = sqlite3_cpp_detail::open_readonly;
export inline constexpr int SQLITE_NULL = sqlite3_cpp_detail::null_code;
export inline constexpr int SQLITE_INTEGER = sqlite3_cpp_detail::integer_code;
export inline constexpr int SQLITE_FLOAT = sqlite3_cpp_detail::float_code;
export inline constexpr int SQLITE_TEXT = sqlite3_cpp_detail::text_code;
export inline constexpr int SQLITE_BLOB = sqlite3_cpp_detail::blob_code;
export inline constexpr int SQLITE_NOMEM = sqlite3_cpp_detail::nomem_code;
