#!/usr/bin/env python3
"""Update mechanical wrappers and module exports, or report coverage for sqlite3.h."""

import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "include/sqlite3.hpp"
MODULE = ROOT / "modules/sqlite3.cppm"

# Every forwarding rule borrows the handle for the duration of the call.
FORWARDS = {
    "stmt": [
        ("int", "column_count", ()),
        ("const char *", "column_name", ("int i",)),
        ("sqlite3_value *", "column_value", ("int i",)),
        ("int", "bind_value", ("int i", "const sqlite3_value *value")),
    ],
    "db": [("int", "limit", ("int id", "int value"))],
    "blob": [
        ("int", "blob_reopen", ("sqlite3_int64 rowid",)),
        ("int", "blob_bytes", ()),
        ("int", "blob_read", ("void *data", "int bytes", "int offset")),
        ("int", "blob_write", ("const void *data", "int bytes", "int offset")),
    ],
    "backup": [
        ("int", "backup_step", ("int pages",)),
        ("int", "backup_remaining", ()),
        ("int", "backup_pagecount", ()),
    ],
    "value": [
        (result, "value_" + suffix, ())
        for suffix, result in (
            ("blob", "const void *"), ("bytes", "int"), ("double", "double"),
            ("int", "int"), ("int64", "sqlite3_int64"), ("numeric_type", "int"),
            ("text", "const unsigned char *"), ("type", "int"),
        )
    ],
}
RAW = ("sqlite3_bind_blob64", "sqlite3_context", "sqlite3_create_function",
       "sqlite3_db_handle", "sqlite3_libversion", "sqlite3_libversion_number",
       "sqlite3_result_int", "sqlite3_sourceid", "sqlite3_wal_checkpoint_v2")
CONSTANTS = """
OK ERROR INTERNAL PERM ABORT BUSY LOCKED NOMEM READONLY INTERRUPT IOERR CORRUPT
NOTFOUND FULL CANTOPEN PROTOCOL EMPTY SCHEMA TOOBIG CONSTRAINT MISMATCH MISUSE
NOLFS AUTH FORMAT RANGE NOTADB NOTICE WARNING ROW DONE
INTEGER FLOAT TEXT BLOB NULL
OPEN_READONLY OPEN_READWRITE OPEN_CREATE OPEN_URI OPEN_MEMORY OPEN_NOMUTEX
OPEN_FULLMUTEX OPEN_SHAREDCACHE OPEN_PRIVATECACHE OPEN_NOFOLLOW OPEN_EXRESCODE
PREPARE_PERSISTENT PREPARE_NORMALIZE PREPARE_NO_VTAB PREPARE_DONT_LOG
UTF8 UTF16LE UTF16BE UTF16 UTF16_ALIGNED
STMTSTATUS_FULLSCAN_STEP STMTSTATUS_SORT STMTSTATUS_AUTOINDEX STMTSTATUS_VM_STEP
STMTSTATUS_REPREPARE STMTSTATUS_RUN STMTSTATUS_FILTER_MISS STMTSTATUS_FILTER_HIT STMTSTATUS_MEMUSED
LIMIT_LENGTH LIMIT_SQL_LENGTH LIMIT_COLUMN LIMIT_EXPR_DEPTH LIMIT_COMPOUND_SELECT
LIMIT_VDBE_OP LIMIT_FUNCTION_ARG LIMIT_ATTACHED LIMIT_LIKE_PATTERN_LENGTH
LIMIT_VARIABLE_NUMBER LIMIT_TRIGGER_DEPTH LIMIT_WORKER_THREADS
CHECKPOINT_PASSIVE CHECKPOINT_FULL CHECKPOINT_RESTART CHECKPOINT_TRUNCATE CHECKPOINT_NOOP
TXN_NONE TXN_READ TXN_WRITE SERIALIZE_NOCOPY
""".split()


def section(source, label, body):
    start = f"// BEGIN GENERATED {label}\n"
    end = f"// END GENERATED {label}\n"
    updated, count = re.subn(re.escape(start) + ".*?" + re.escape(end),
                             lambda _: start + body + end, source, flags=re.S)
    if count != 1:
        raise ValueError(f"Expected one generated section for {label}, found {count}")
    return updated


def forwarders():
    lines = []
    for handle, rules in FORWARDS.items():
        if handle == "value":
            lines.append("#if SQLITE_VERSION_NUMBER >= 3008011")
        for result, suffix, params in rules:
            name = "sqlite3_" + suffix
            args = ", ".join([f"const sqlite3_{handle}_ptr &handle", *params])
            values = ", ".join(["handle.get()", *(re.search(r"\w+$", p)[0] for p in params)])
            space = "" if result.endswith("*") else " "
            lines.extend((f"inline {result}{space}{name}({args}) noexcept {{",
                          f"    return ::{name}({values});", "}", ""))
        if handle == "value":
            lines.append("#endif")
    return "\n".join(lines) + "\n"


def module_exports():
    names = set(RAW)
    for handle, rules in FORWARDS.items():
        if handle != "value":
            names.update("sqlite3_" + suffix for _, suffix, _ in rules)
    lines = [f"export using ::{name};" for name in sorted(names)]
    lines.append("#if SQLITE_VERSION_NUMBER >= 3008011")
    lines.extend(f"export using ::sqlite3_{suffix};" for _, suffix, _ in FORWARDS["value"])
    lines.extend(("export using ::sqlite3_value_dup_owned;", "#endif"))
    lines.extend((
        "#if SQLITE_VERSION_NUMBER >= 3034000",
        "export using ::sqlite3_txn_state;",
        "#endif",
        "#if defined(SQLITE_SERIALIZE_NOCOPY) && !defined(SQLITE_OMIT_DESERIALIZE) && \\",
        "    (SQLITE_VERSION_NUMBER >= 3036000 || defined(SQLITE_ENABLE_DESERIALIZE))",
        "export using ::sqlite3_serialize;",
        "#endif",
    ))
    return "\n".join(lines) + "\n"


def module_constants():
    lines = []
    for suffix in CONSTANTS:
        macro = "SQLITE_" + suffix
        name = "macro_" + suffix.lower()
        kind = "unsigned int" if suffix.startswith("PREPARE_") else "int"
        lines.extend((f"#ifdef {macro}", "namespace sqlite3_cpp_detail {",
                      f"inline constexpr {kind} {name} = {macro};", "}",
                      f"#undef {macro}",
                      f"export inline constexpr {kind} {macro} = sqlite3_cpp_detail::{name};",
                      "#endif", ""))
    return "\n".join(lines)


def report(path, header, module):
    public = path.read_text(encoding="utf-8")
    uncommented = re.sub(r"/\*.*?\*/|//[^\n]*", "", public, flags=re.S)
    raw = set(re.findall(r"\bSQLITE_API\b[^;]*?\b(sqlite3\w+)\s*\(", uncommented))
    macros = set(re.findall(r"^\s*#\s*define\s+(SQLITE_\w+)(?=\s)", uncommented, re.M))
    exported = set(re.findall(r"\busing ::(sqlite3_\w+);", module))
    constants = set(re.findall(r"^export inline [^\n=]+\b(SQLITE_\w+)\s*=", module, re.M))
    wrappers = set(re.findall(r"\binline\s+[^\n{]+?\b(sqlite3_\w+)\s*\(", header))
    print("sqlite3cpp API coverage")
    print(f"Raw exports {len(raw & exported)}/{len(raw)}")
    print(f"Exported object-like macros {len(macros & constants)}/{len(macros)}")
    print(f"C++ wrapper names {len(wrappers & exported)}")
    print("Generated borrowed-handle wrappers", sum(map(len, FORWARDS.values())))
    guarded = set(re.findall(
        r"^#if SQLITE_VERSION_NUMBER[^\n]*\n(.*?)^#endif", module, re.M | re.S))
    versioned = {name for block in guarded for name in re.findall(r"using ::(sqlite3_\w+);", block)}
    optional = {name for name in raw if name.startswith((
        "sqlite3_session", "sqlite3session_", "sqlite3changeset_", "sqlite3changegroup_",
        "sqlite3rebaser_", "sqlite3_snapshot_", "sqlite3_rtree_", "sqlite3_preupdate_",
        "sqlite3_serialize", "sqlite3_deserialize", "sqlite3_load_extension",
        "sqlite3_enable_load_extension",
    ))}
    print("Reported declarations are textual and can include version- or build-dependent APIs.")
    ownership_producers = {
        "sqlite3_open", "sqlite3_open_v2", "sqlite3_prepare_v2", "sqlite3_prepare_v3",
        "sqlite3_exec", "sqlite3_blob_open", "sqlite3_backup_init", "sqlite3_value_dup_owned",
    }
    ownership_consumers = {
        "sqlite3_close", "sqlite3_close_v2", "sqlite3_finalize", "sqlite3_blob_close",
        "sqlite3_backup_finish", "sqlite3_value_free",
    }
    modern = set(re.findall(
        r"\b(sqlite3_\w+)\([^;{}]*?std::(?:string_view|span)\b", header))
    for label, items in (
        ("Raw declarations outside module exports", raw - exported),
        ("Object-like macros outside module exports", macros - constants),
        ("Exported C++ wrapper names", wrappers & exported),
        ("Ownership-producing wrappers", ownership_producers & wrappers & exported),
        ("Ownership-consuming wrappers", ownership_consumers & wrappers & exported),
        ("Wrappers with views or spans", modern & wrappers & exported),
        ("Special macro exports", {"SQLITE_STATIC", "SQLITE_TRANSIENT"} & constants),
        ("Version-guarded module exports", versioned),
        ("Optional extension declarations outside module exports", optional - exported),
    ):
        print(f"\n{label}")
        print("\n".join(sorted(items)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--check", action="store_true")
    mode.add_argument("--report", type=Path, metavar="SQLITE3_HEADER")
    args = parser.parse_args()
    header = HEADER.read_text(encoding="utf-8")
    module = MODULE.read_text(encoding="utf-8")
    if args.report:
        report(args.report, header, module)
        return

    expected = {
        HEADER: section(header, "FORWARDERS", forwarders()),
        MODULE: section(section(module, "EXPORTS", module_exports()),
                        "CONSTANTS", module_constants()),
    }
    for path, original in ((HEADER, header), (MODULE, module)):
        if args.check and original != expected[path]:
            parser.exit(1, f"{path.relative_to(ROOT)} needs regeneration\n")
        if not args.check and original != expected[path]:
            path.write_text(expected[path], encoding="utf-8")


if __name__ == "__main__":
    main()
