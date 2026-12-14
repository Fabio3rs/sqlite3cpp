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
    using ::sqlite3_transaction;
    using ::sqlite3_transaction_mode;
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

// BEGIN GENERATED EXPORTS
export using ::sqlite3_backup_pagecount;
export using ::sqlite3_backup_remaining;
export using ::sqlite3_backup_step;
export using ::sqlite3_bind_blob64;
export using ::sqlite3_bind_value;
export using ::sqlite3_blob_bytes;
export using ::sqlite3_blob_read;
export using ::sqlite3_blob_reopen;
export using ::sqlite3_blob_write;
export using ::sqlite3_column_count;
export using ::sqlite3_column_name;
export using ::sqlite3_column_value;
export using ::sqlite3_context;
export using ::sqlite3_create_function;
export using ::sqlite3_db_handle;
export using ::sqlite3_libversion;
export using ::sqlite3_libversion_number;
export using ::sqlite3_limit;
export using ::sqlite3_result_int;
export using ::sqlite3_sourceid;
export using ::sqlite3_wal_checkpoint_v2;
#if SQLITE_VERSION_NUMBER >= 3008011
export using ::sqlite3_value_blob;
export using ::sqlite3_value_bytes;
export using ::sqlite3_value_double;
export using ::sqlite3_value_int;
export using ::sqlite3_value_int64;
export using ::sqlite3_value_numeric_type;
export using ::sqlite3_value_text;
export using ::sqlite3_value_type;
export using ::sqlite3_value_dup_owned;
#endif
#if SQLITE_VERSION_NUMBER >= 3034000
export using ::sqlite3_txn_state;
#endif
#if defined(SQLITE_SERIALIZE_NOCOPY) && !defined(SQLITE_OMIT_DESERIALIZE) && \
    (SQLITE_VERSION_NUMBER >= 3036000 || defined(SQLITE_ENABLE_DESERIALIZE))
export using ::sqlite3_serialize;
#endif
// END GENERATED EXPORTS

// Capture SQLite's macro values before declaring importable constants.
// BEGIN GENERATED CONSTANTS
#ifdef SQLITE_OK
namespace sqlite3_cpp_detail {
inline constexpr int macro_ok = SQLITE_OK;
}
#undef SQLITE_OK
export inline constexpr int SQLITE_OK = sqlite3_cpp_detail::macro_ok;
#endif

#ifdef SQLITE_ERROR
namespace sqlite3_cpp_detail {
inline constexpr int macro_error = SQLITE_ERROR;
}
#undef SQLITE_ERROR
export inline constexpr int SQLITE_ERROR = sqlite3_cpp_detail::macro_error;
#endif

#ifdef SQLITE_INTERNAL
namespace sqlite3_cpp_detail {
inline constexpr int macro_internal = SQLITE_INTERNAL;
}
#undef SQLITE_INTERNAL
export inline constexpr int SQLITE_INTERNAL = sqlite3_cpp_detail::macro_internal;
#endif

#ifdef SQLITE_PERM
namespace sqlite3_cpp_detail {
inline constexpr int macro_perm = SQLITE_PERM;
}
#undef SQLITE_PERM
export inline constexpr int SQLITE_PERM = sqlite3_cpp_detail::macro_perm;
#endif

#ifdef SQLITE_ABORT
namespace sqlite3_cpp_detail {
inline constexpr int macro_abort = SQLITE_ABORT;
}
#undef SQLITE_ABORT
export inline constexpr int SQLITE_ABORT = sqlite3_cpp_detail::macro_abort;
#endif

#ifdef SQLITE_BUSY
namespace sqlite3_cpp_detail {
inline constexpr int macro_busy = SQLITE_BUSY;
}
#undef SQLITE_BUSY
export inline constexpr int SQLITE_BUSY = sqlite3_cpp_detail::macro_busy;
#endif

#ifdef SQLITE_LOCKED
namespace sqlite3_cpp_detail {
inline constexpr int macro_locked = SQLITE_LOCKED;
}
#undef SQLITE_LOCKED
export inline constexpr int SQLITE_LOCKED = sqlite3_cpp_detail::macro_locked;
#endif

#ifdef SQLITE_NOMEM
namespace sqlite3_cpp_detail {
inline constexpr int macro_nomem = SQLITE_NOMEM;
}
#undef SQLITE_NOMEM
export inline constexpr int SQLITE_NOMEM = sqlite3_cpp_detail::macro_nomem;
#endif

#ifdef SQLITE_READONLY
namespace sqlite3_cpp_detail {
inline constexpr int macro_readonly = SQLITE_READONLY;
}
#undef SQLITE_READONLY
export inline constexpr int SQLITE_READONLY = sqlite3_cpp_detail::macro_readonly;
#endif

#ifdef SQLITE_INTERRUPT
namespace sqlite3_cpp_detail {
inline constexpr int macro_interrupt = SQLITE_INTERRUPT;
}
#undef SQLITE_INTERRUPT
export inline constexpr int SQLITE_INTERRUPT = sqlite3_cpp_detail::macro_interrupt;
#endif

#ifdef SQLITE_IOERR
namespace sqlite3_cpp_detail {
inline constexpr int macro_ioerr = SQLITE_IOERR;
}
#undef SQLITE_IOERR
export inline constexpr int SQLITE_IOERR = sqlite3_cpp_detail::macro_ioerr;
#endif

#ifdef SQLITE_CORRUPT
namespace sqlite3_cpp_detail {
inline constexpr int macro_corrupt = SQLITE_CORRUPT;
}
#undef SQLITE_CORRUPT
export inline constexpr int SQLITE_CORRUPT = sqlite3_cpp_detail::macro_corrupt;
#endif

#ifdef SQLITE_NOTFOUND
namespace sqlite3_cpp_detail {
inline constexpr int macro_notfound = SQLITE_NOTFOUND;
}
#undef SQLITE_NOTFOUND
export inline constexpr int SQLITE_NOTFOUND = sqlite3_cpp_detail::macro_notfound;
#endif

#ifdef SQLITE_FULL
namespace sqlite3_cpp_detail {
inline constexpr int macro_full = SQLITE_FULL;
}
#undef SQLITE_FULL
export inline constexpr int SQLITE_FULL = sqlite3_cpp_detail::macro_full;
#endif

#ifdef SQLITE_CANTOPEN
namespace sqlite3_cpp_detail {
inline constexpr int macro_cantopen = SQLITE_CANTOPEN;
}
#undef SQLITE_CANTOPEN
export inline constexpr int SQLITE_CANTOPEN = sqlite3_cpp_detail::macro_cantopen;
#endif

#ifdef SQLITE_PROTOCOL
namespace sqlite3_cpp_detail {
inline constexpr int macro_protocol = SQLITE_PROTOCOL;
}
#undef SQLITE_PROTOCOL
export inline constexpr int SQLITE_PROTOCOL = sqlite3_cpp_detail::macro_protocol;
#endif

#ifdef SQLITE_EMPTY
namespace sqlite3_cpp_detail {
inline constexpr int macro_empty = SQLITE_EMPTY;
}
#undef SQLITE_EMPTY
export inline constexpr int SQLITE_EMPTY = sqlite3_cpp_detail::macro_empty;
#endif

#ifdef SQLITE_SCHEMA
namespace sqlite3_cpp_detail {
inline constexpr int macro_schema = SQLITE_SCHEMA;
}
#undef SQLITE_SCHEMA
export inline constexpr int SQLITE_SCHEMA = sqlite3_cpp_detail::macro_schema;
#endif

#ifdef SQLITE_TOOBIG
namespace sqlite3_cpp_detail {
inline constexpr int macro_toobig = SQLITE_TOOBIG;
}
#undef SQLITE_TOOBIG
export inline constexpr int SQLITE_TOOBIG = sqlite3_cpp_detail::macro_toobig;
#endif

#ifdef SQLITE_CONSTRAINT
namespace sqlite3_cpp_detail {
inline constexpr int macro_constraint = SQLITE_CONSTRAINT;
}
#undef SQLITE_CONSTRAINT
export inline constexpr int SQLITE_CONSTRAINT = sqlite3_cpp_detail::macro_constraint;
#endif

#ifdef SQLITE_MISMATCH
namespace sqlite3_cpp_detail {
inline constexpr int macro_mismatch = SQLITE_MISMATCH;
}
#undef SQLITE_MISMATCH
export inline constexpr int SQLITE_MISMATCH = sqlite3_cpp_detail::macro_mismatch;
#endif

#ifdef SQLITE_MISUSE
namespace sqlite3_cpp_detail {
inline constexpr int macro_misuse = SQLITE_MISUSE;
}
#undef SQLITE_MISUSE
export inline constexpr int SQLITE_MISUSE = sqlite3_cpp_detail::macro_misuse;
#endif

#ifdef SQLITE_NOLFS
namespace sqlite3_cpp_detail {
inline constexpr int macro_nolfs = SQLITE_NOLFS;
}
#undef SQLITE_NOLFS
export inline constexpr int SQLITE_NOLFS = sqlite3_cpp_detail::macro_nolfs;
#endif

#ifdef SQLITE_AUTH
namespace sqlite3_cpp_detail {
inline constexpr int macro_auth = SQLITE_AUTH;
}
#undef SQLITE_AUTH
export inline constexpr int SQLITE_AUTH = sqlite3_cpp_detail::macro_auth;
#endif

#ifdef SQLITE_FORMAT
namespace sqlite3_cpp_detail {
inline constexpr int macro_format = SQLITE_FORMAT;
}
#undef SQLITE_FORMAT
export inline constexpr int SQLITE_FORMAT = sqlite3_cpp_detail::macro_format;
#endif

#ifdef SQLITE_RANGE
namespace sqlite3_cpp_detail {
inline constexpr int macro_range = SQLITE_RANGE;
}
#undef SQLITE_RANGE
export inline constexpr int SQLITE_RANGE = sqlite3_cpp_detail::macro_range;
#endif

#ifdef SQLITE_NOTADB
namespace sqlite3_cpp_detail {
inline constexpr int macro_notadb = SQLITE_NOTADB;
}
#undef SQLITE_NOTADB
export inline constexpr int SQLITE_NOTADB = sqlite3_cpp_detail::macro_notadb;
#endif

#ifdef SQLITE_NOTICE
namespace sqlite3_cpp_detail {
inline constexpr int macro_notice = SQLITE_NOTICE;
}
#undef SQLITE_NOTICE
export inline constexpr int SQLITE_NOTICE = sqlite3_cpp_detail::macro_notice;
#endif

#ifdef SQLITE_WARNING
namespace sqlite3_cpp_detail {
inline constexpr int macro_warning = SQLITE_WARNING;
}
#undef SQLITE_WARNING
export inline constexpr int SQLITE_WARNING = sqlite3_cpp_detail::macro_warning;
#endif

#ifdef SQLITE_ROW
namespace sqlite3_cpp_detail {
inline constexpr int macro_row = SQLITE_ROW;
}
#undef SQLITE_ROW
export inline constexpr int SQLITE_ROW = sqlite3_cpp_detail::macro_row;
#endif

#ifdef SQLITE_DONE
namespace sqlite3_cpp_detail {
inline constexpr int macro_done = SQLITE_DONE;
}
#undef SQLITE_DONE
export inline constexpr int SQLITE_DONE = sqlite3_cpp_detail::macro_done;
#endif

#ifdef SQLITE_INTEGER
namespace sqlite3_cpp_detail {
inline constexpr int macro_integer = SQLITE_INTEGER;
}
#undef SQLITE_INTEGER
export inline constexpr int SQLITE_INTEGER = sqlite3_cpp_detail::macro_integer;
#endif

#ifdef SQLITE_FLOAT
namespace sqlite3_cpp_detail {
inline constexpr int macro_float = SQLITE_FLOAT;
}
#undef SQLITE_FLOAT
export inline constexpr int SQLITE_FLOAT = sqlite3_cpp_detail::macro_float;
#endif

#ifdef SQLITE_TEXT
namespace sqlite3_cpp_detail {
inline constexpr int macro_text = SQLITE_TEXT;
}
#undef SQLITE_TEXT
export inline constexpr int SQLITE_TEXT = sqlite3_cpp_detail::macro_text;
#endif

#ifdef SQLITE_BLOB
namespace sqlite3_cpp_detail {
inline constexpr int macro_blob = SQLITE_BLOB;
}
#undef SQLITE_BLOB
export inline constexpr int SQLITE_BLOB = sqlite3_cpp_detail::macro_blob;
#endif

#ifdef SQLITE_NULL
namespace sqlite3_cpp_detail {
inline constexpr int macro_null = SQLITE_NULL;
}
#undef SQLITE_NULL
export inline constexpr int SQLITE_NULL = sqlite3_cpp_detail::macro_null;
#endif

#ifdef SQLITE_OPEN_READONLY
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_readonly = SQLITE_OPEN_READONLY;
}
#undef SQLITE_OPEN_READONLY
export inline constexpr int SQLITE_OPEN_READONLY = sqlite3_cpp_detail::macro_open_readonly;
#endif

#ifdef SQLITE_OPEN_READWRITE
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_readwrite = SQLITE_OPEN_READWRITE;
}
#undef SQLITE_OPEN_READWRITE
export inline constexpr int SQLITE_OPEN_READWRITE = sqlite3_cpp_detail::macro_open_readwrite;
#endif

#ifdef SQLITE_OPEN_CREATE
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_create = SQLITE_OPEN_CREATE;
}
#undef SQLITE_OPEN_CREATE
export inline constexpr int SQLITE_OPEN_CREATE = sqlite3_cpp_detail::macro_open_create;
#endif

#ifdef SQLITE_OPEN_URI
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_uri = SQLITE_OPEN_URI;
}
#undef SQLITE_OPEN_URI
export inline constexpr int SQLITE_OPEN_URI = sqlite3_cpp_detail::macro_open_uri;
#endif

#ifdef SQLITE_OPEN_MEMORY
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_memory = SQLITE_OPEN_MEMORY;
}
#undef SQLITE_OPEN_MEMORY
export inline constexpr int SQLITE_OPEN_MEMORY = sqlite3_cpp_detail::macro_open_memory;
#endif

#ifdef SQLITE_OPEN_NOMUTEX
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_nomutex = SQLITE_OPEN_NOMUTEX;
}
#undef SQLITE_OPEN_NOMUTEX
export inline constexpr int SQLITE_OPEN_NOMUTEX = sqlite3_cpp_detail::macro_open_nomutex;
#endif

#ifdef SQLITE_OPEN_FULLMUTEX
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_fullmutex = SQLITE_OPEN_FULLMUTEX;
}
#undef SQLITE_OPEN_FULLMUTEX
export inline constexpr int SQLITE_OPEN_FULLMUTEX = sqlite3_cpp_detail::macro_open_fullmutex;
#endif

#ifdef SQLITE_OPEN_SHAREDCACHE
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_sharedcache = SQLITE_OPEN_SHAREDCACHE;
}
#undef SQLITE_OPEN_SHAREDCACHE
export inline constexpr int SQLITE_OPEN_SHAREDCACHE = sqlite3_cpp_detail::macro_open_sharedcache;
#endif

#ifdef SQLITE_OPEN_PRIVATECACHE
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_privatecache = SQLITE_OPEN_PRIVATECACHE;
}
#undef SQLITE_OPEN_PRIVATECACHE
export inline constexpr int SQLITE_OPEN_PRIVATECACHE = sqlite3_cpp_detail::macro_open_privatecache;
#endif

#ifdef SQLITE_OPEN_NOFOLLOW
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_nofollow = SQLITE_OPEN_NOFOLLOW;
}
#undef SQLITE_OPEN_NOFOLLOW
export inline constexpr int SQLITE_OPEN_NOFOLLOW = sqlite3_cpp_detail::macro_open_nofollow;
#endif

#ifdef SQLITE_OPEN_EXRESCODE
namespace sqlite3_cpp_detail {
inline constexpr int macro_open_exrescode = SQLITE_OPEN_EXRESCODE;
}
#undef SQLITE_OPEN_EXRESCODE
export inline constexpr int SQLITE_OPEN_EXRESCODE = sqlite3_cpp_detail::macro_open_exrescode;
#endif

#ifdef SQLITE_PREPARE_PERSISTENT
namespace sqlite3_cpp_detail {
inline constexpr unsigned int macro_prepare_persistent = SQLITE_PREPARE_PERSISTENT;
}
#undef SQLITE_PREPARE_PERSISTENT
export inline constexpr unsigned int SQLITE_PREPARE_PERSISTENT = sqlite3_cpp_detail::macro_prepare_persistent;
#endif

#ifdef SQLITE_PREPARE_NORMALIZE
namespace sqlite3_cpp_detail {
inline constexpr unsigned int macro_prepare_normalize = SQLITE_PREPARE_NORMALIZE;
}
#undef SQLITE_PREPARE_NORMALIZE
export inline constexpr unsigned int SQLITE_PREPARE_NORMALIZE = sqlite3_cpp_detail::macro_prepare_normalize;
#endif

#ifdef SQLITE_PREPARE_NO_VTAB
namespace sqlite3_cpp_detail {
inline constexpr unsigned int macro_prepare_no_vtab = SQLITE_PREPARE_NO_VTAB;
}
#undef SQLITE_PREPARE_NO_VTAB
export inline constexpr unsigned int SQLITE_PREPARE_NO_VTAB = sqlite3_cpp_detail::macro_prepare_no_vtab;
#endif

#ifdef SQLITE_PREPARE_DONT_LOG
namespace sqlite3_cpp_detail {
inline constexpr unsigned int macro_prepare_dont_log = SQLITE_PREPARE_DONT_LOG;
}
#undef SQLITE_PREPARE_DONT_LOG
export inline constexpr unsigned int SQLITE_PREPARE_DONT_LOG = sqlite3_cpp_detail::macro_prepare_dont_log;
#endif

#ifdef SQLITE_UTF8
namespace sqlite3_cpp_detail {
inline constexpr int macro_utf8 = SQLITE_UTF8;
}
#undef SQLITE_UTF8
export inline constexpr int SQLITE_UTF8 = sqlite3_cpp_detail::macro_utf8;
#endif

#ifdef SQLITE_UTF16LE
namespace sqlite3_cpp_detail {
inline constexpr int macro_utf16le = SQLITE_UTF16LE;
}
#undef SQLITE_UTF16LE
export inline constexpr int SQLITE_UTF16LE = sqlite3_cpp_detail::macro_utf16le;
#endif

#ifdef SQLITE_UTF16BE
namespace sqlite3_cpp_detail {
inline constexpr int macro_utf16be = SQLITE_UTF16BE;
}
#undef SQLITE_UTF16BE
export inline constexpr int SQLITE_UTF16BE = sqlite3_cpp_detail::macro_utf16be;
#endif

#ifdef SQLITE_UTF16
namespace sqlite3_cpp_detail {
inline constexpr int macro_utf16 = SQLITE_UTF16;
}
#undef SQLITE_UTF16
export inline constexpr int SQLITE_UTF16 = sqlite3_cpp_detail::macro_utf16;
#endif

#ifdef SQLITE_UTF16_ALIGNED
namespace sqlite3_cpp_detail {
inline constexpr int macro_utf16_aligned = SQLITE_UTF16_ALIGNED;
}
#undef SQLITE_UTF16_ALIGNED
export inline constexpr int SQLITE_UTF16_ALIGNED = sqlite3_cpp_detail::macro_utf16_aligned;
#endif

#ifdef SQLITE_STMTSTATUS_FULLSCAN_STEP
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_fullscan_step = SQLITE_STMTSTATUS_FULLSCAN_STEP;
}
#undef SQLITE_STMTSTATUS_FULLSCAN_STEP
export inline constexpr int SQLITE_STMTSTATUS_FULLSCAN_STEP = sqlite3_cpp_detail::macro_stmtstatus_fullscan_step;
#endif

#ifdef SQLITE_STMTSTATUS_SORT
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_sort = SQLITE_STMTSTATUS_SORT;
}
#undef SQLITE_STMTSTATUS_SORT
export inline constexpr int SQLITE_STMTSTATUS_SORT = sqlite3_cpp_detail::macro_stmtstatus_sort;
#endif

#ifdef SQLITE_STMTSTATUS_AUTOINDEX
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_autoindex = SQLITE_STMTSTATUS_AUTOINDEX;
}
#undef SQLITE_STMTSTATUS_AUTOINDEX
export inline constexpr int SQLITE_STMTSTATUS_AUTOINDEX = sqlite3_cpp_detail::macro_stmtstatus_autoindex;
#endif

#ifdef SQLITE_STMTSTATUS_VM_STEP
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_vm_step = SQLITE_STMTSTATUS_VM_STEP;
}
#undef SQLITE_STMTSTATUS_VM_STEP
export inline constexpr int SQLITE_STMTSTATUS_VM_STEP = sqlite3_cpp_detail::macro_stmtstatus_vm_step;
#endif

#ifdef SQLITE_STMTSTATUS_REPREPARE
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_reprepare = SQLITE_STMTSTATUS_REPREPARE;
}
#undef SQLITE_STMTSTATUS_REPREPARE
export inline constexpr int SQLITE_STMTSTATUS_REPREPARE = sqlite3_cpp_detail::macro_stmtstatus_reprepare;
#endif

#ifdef SQLITE_STMTSTATUS_RUN
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_run = SQLITE_STMTSTATUS_RUN;
}
#undef SQLITE_STMTSTATUS_RUN
export inline constexpr int SQLITE_STMTSTATUS_RUN = sqlite3_cpp_detail::macro_stmtstatus_run;
#endif

#ifdef SQLITE_STMTSTATUS_FILTER_MISS
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_filter_miss = SQLITE_STMTSTATUS_FILTER_MISS;
}
#undef SQLITE_STMTSTATUS_FILTER_MISS
export inline constexpr int SQLITE_STMTSTATUS_FILTER_MISS = sqlite3_cpp_detail::macro_stmtstatus_filter_miss;
#endif

#ifdef SQLITE_STMTSTATUS_FILTER_HIT
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_filter_hit = SQLITE_STMTSTATUS_FILTER_HIT;
}
#undef SQLITE_STMTSTATUS_FILTER_HIT
export inline constexpr int SQLITE_STMTSTATUS_FILTER_HIT = sqlite3_cpp_detail::macro_stmtstatus_filter_hit;
#endif

#ifdef SQLITE_STMTSTATUS_MEMUSED
namespace sqlite3_cpp_detail {
inline constexpr int macro_stmtstatus_memused = SQLITE_STMTSTATUS_MEMUSED;
}
#undef SQLITE_STMTSTATUS_MEMUSED
export inline constexpr int SQLITE_STMTSTATUS_MEMUSED = sqlite3_cpp_detail::macro_stmtstatus_memused;
#endif

#ifdef SQLITE_LIMIT_LENGTH
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_length = SQLITE_LIMIT_LENGTH;
}
#undef SQLITE_LIMIT_LENGTH
export inline constexpr int SQLITE_LIMIT_LENGTH = sqlite3_cpp_detail::macro_limit_length;
#endif

#ifdef SQLITE_LIMIT_SQL_LENGTH
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_sql_length = SQLITE_LIMIT_SQL_LENGTH;
}
#undef SQLITE_LIMIT_SQL_LENGTH
export inline constexpr int SQLITE_LIMIT_SQL_LENGTH = sqlite3_cpp_detail::macro_limit_sql_length;
#endif

#ifdef SQLITE_LIMIT_COLUMN
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_column = SQLITE_LIMIT_COLUMN;
}
#undef SQLITE_LIMIT_COLUMN
export inline constexpr int SQLITE_LIMIT_COLUMN = sqlite3_cpp_detail::macro_limit_column;
#endif

#ifdef SQLITE_LIMIT_EXPR_DEPTH
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_expr_depth = SQLITE_LIMIT_EXPR_DEPTH;
}
#undef SQLITE_LIMIT_EXPR_DEPTH
export inline constexpr int SQLITE_LIMIT_EXPR_DEPTH = sqlite3_cpp_detail::macro_limit_expr_depth;
#endif

#ifdef SQLITE_LIMIT_COMPOUND_SELECT
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_compound_select = SQLITE_LIMIT_COMPOUND_SELECT;
}
#undef SQLITE_LIMIT_COMPOUND_SELECT
export inline constexpr int SQLITE_LIMIT_COMPOUND_SELECT = sqlite3_cpp_detail::macro_limit_compound_select;
#endif

#ifdef SQLITE_LIMIT_VDBE_OP
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_vdbe_op = SQLITE_LIMIT_VDBE_OP;
}
#undef SQLITE_LIMIT_VDBE_OP
export inline constexpr int SQLITE_LIMIT_VDBE_OP = sqlite3_cpp_detail::macro_limit_vdbe_op;
#endif

#ifdef SQLITE_LIMIT_FUNCTION_ARG
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_function_arg = SQLITE_LIMIT_FUNCTION_ARG;
}
#undef SQLITE_LIMIT_FUNCTION_ARG
export inline constexpr int SQLITE_LIMIT_FUNCTION_ARG = sqlite3_cpp_detail::macro_limit_function_arg;
#endif

#ifdef SQLITE_LIMIT_ATTACHED
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_attached = SQLITE_LIMIT_ATTACHED;
}
#undef SQLITE_LIMIT_ATTACHED
export inline constexpr int SQLITE_LIMIT_ATTACHED = sqlite3_cpp_detail::macro_limit_attached;
#endif

#ifdef SQLITE_LIMIT_LIKE_PATTERN_LENGTH
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_like_pattern_length = SQLITE_LIMIT_LIKE_PATTERN_LENGTH;
}
#undef SQLITE_LIMIT_LIKE_PATTERN_LENGTH
export inline constexpr int SQLITE_LIMIT_LIKE_PATTERN_LENGTH = sqlite3_cpp_detail::macro_limit_like_pattern_length;
#endif

#ifdef SQLITE_LIMIT_VARIABLE_NUMBER
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_variable_number = SQLITE_LIMIT_VARIABLE_NUMBER;
}
#undef SQLITE_LIMIT_VARIABLE_NUMBER
export inline constexpr int SQLITE_LIMIT_VARIABLE_NUMBER = sqlite3_cpp_detail::macro_limit_variable_number;
#endif

#ifdef SQLITE_LIMIT_TRIGGER_DEPTH
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_trigger_depth = SQLITE_LIMIT_TRIGGER_DEPTH;
}
#undef SQLITE_LIMIT_TRIGGER_DEPTH
export inline constexpr int SQLITE_LIMIT_TRIGGER_DEPTH = sqlite3_cpp_detail::macro_limit_trigger_depth;
#endif

#ifdef SQLITE_LIMIT_WORKER_THREADS
namespace sqlite3_cpp_detail {
inline constexpr int macro_limit_worker_threads = SQLITE_LIMIT_WORKER_THREADS;
}
#undef SQLITE_LIMIT_WORKER_THREADS
export inline constexpr int SQLITE_LIMIT_WORKER_THREADS = sqlite3_cpp_detail::macro_limit_worker_threads;
#endif

#ifdef SQLITE_CHECKPOINT_PASSIVE
namespace sqlite3_cpp_detail {
inline constexpr int macro_checkpoint_passive = SQLITE_CHECKPOINT_PASSIVE;
}
#undef SQLITE_CHECKPOINT_PASSIVE
export inline constexpr int SQLITE_CHECKPOINT_PASSIVE = sqlite3_cpp_detail::macro_checkpoint_passive;
#endif

#ifdef SQLITE_CHECKPOINT_FULL
namespace sqlite3_cpp_detail {
inline constexpr int macro_checkpoint_full = SQLITE_CHECKPOINT_FULL;
}
#undef SQLITE_CHECKPOINT_FULL
export inline constexpr int SQLITE_CHECKPOINT_FULL = sqlite3_cpp_detail::macro_checkpoint_full;
#endif

#ifdef SQLITE_CHECKPOINT_RESTART
namespace sqlite3_cpp_detail {
inline constexpr int macro_checkpoint_restart = SQLITE_CHECKPOINT_RESTART;
}
#undef SQLITE_CHECKPOINT_RESTART
export inline constexpr int SQLITE_CHECKPOINT_RESTART = sqlite3_cpp_detail::macro_checkpoint_restart;
#endif

#ifdef SQLITE_CHECKPOINT_TRUNCATE
namespace sqlite3_cpp_detail {
inline constexpr int macro_checkpoint_truncate = SQLITE_CHECKPOINT_TRUNCATE;
}
#undef SQLITE_CHECKPOINT_TRUNCATE
export inline constexpr int SQLITE_CHECKPOINT_TRUNCATE = sqlite3_cpp_detail::macro_checkpoint_truncate;
#endif

#ifdef SQLITE_CHECKPOINT_NOOP
namespace sqlite3_cpp_detail {
inline constexpr int macro_checkpoint_noop = SQLITE_CHECKPOINT_NOOP;
}
#undef SQLITE_CHECKPOINT_NOOP
export inline constexpr int SQLITE_CHECKPOINT_NOOP = sqlite3_cpp_detail::macro_checkpoint_noop;
#endif

#ifdef SQLITE_TXN_NONE
namespace sqlite3_cpp_detail {
inline constexpr int macro_txn_none = SQLITE_TXN_NONE;
}
#undef SQLITE_TXN_NONE
export inline constexpr int SQLITE_TXN_NONE = sqlite3_cpp_detail::macro_txn_none;
#endif

#ifdef SQLITE_TXN_READ
namespace sqlite3_cpp_detail {
inline constexpr int macro_txn_read = SQLITE_TXN_READ;
}
#undef SQLITE_TXN_READ
export inline constexpr int SQLITE_TXN_READ = sqlite3_cpp_detail::macro_txn_read;
#endif

#ifdef SQLITE_TXN_WRITE
namespace sqlite3_cpp_detail {
inline constexpr int macro_txn_write = SQLITE_TXN_WRITE;
}
#undef SQLITE_TXN_WRITE
export inline constexpr int SQLITE_TXN_WRITE = sqlite3_cpp_detail::macro_txn_write;
#endif

#ifdef SQLITE_SERIALIZE_NOCOPY
namespace sqlite3_cpp_detail {
inline constexpr int macro_serialize_nocopy = SQLITE_SERIALIZE_NOCOPY;
}
#undef SQLITE_SERIALIZE_NOCOPY
export inline constexpr int SQLITE_SERIALIZE_NOCOPY = sqlite3_cpp_detail::macro_serialize_nocopy;
#endif
// END GENERATED CONSTANTS

namespace sqlite3_cpp_detail {
inline constexpr sqlite3_destructor_type static_destructor = SQLITE_STATIC;
inline const sqlite3_destructor_type transient_destructor = SQLITE_TRANSIENT;
}
#undef SQLITE_STATIC
#undef SQLITE_TRANSIENT
export inline constexpr sqlite3_destructor_type SQLITE_STATIC = sqlite3_cpp_detail::static_destructor;
export inline const sqlite3_destructor_type SQLITE_TRANSIENT = sqlite3_cpp_detail::transient_destructor;
