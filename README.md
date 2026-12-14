# sqlite3cpp

C++20 overloads for the SQLite API. The library provides RAII smart pointers for
connections, prepared statements, and error messages, with operations that
either return result codes or throw exceptions. It links against the SQLite
library.

> **Project status.** sqlite3cpp is an independent project with no affiliation
> with the official SQLite project. It was developed primarily for the author's
> own use and has had limited testing. Parts of the project were developed with
> help from a large language model (LLM). Use it with caution and verify its
> behavior in your own environment before relying on it in production.

```cpp
#include <sqlite3.hpp>

int main() {
    auto db = sqlite3_open(":memory:");
    auto stmt = sqlite3_prepare_v2(db, "SELECT 42");

    if (sqlite3_step(stmt) != SQLITE_ROW)
        return 1;

    return sqlite3_column_int(stmt, 0) == 42 ? 0 : 1;
}
```

Overloads with output parameters require those smart pointers to be empty on entry.
Overloads that return the resource throw `sqlite3_error` if SQLite reports an error.
Empty SQL or SQL containing only comments can produce an empty statement pointer.
Opening a database with `std::string_view` may allocate memory to add a null
terminator. Statement preparation uses the view's length and avoids that copy.

## Scoped transactions

`sqlite3_transaction` begins a transaction on construction and attempts a rollback
on scope exit unless the transaction has already ended. Call `commit()` to persist
the changes or `rollback()` to discard them explicitly.

```cpp
auto db = sqlite3_open(":memory:");
sqlite3_transaction transaction{db, sqlite3_transaction_mode::immediate};
const int rc = sqlite3_exec(db, "CREATE TABLE items(id INTEGER PRIMARY KEY)");
if (rc != SQLITE_OK)
    throw sqlite3_error(rc, db.get());
transaction.commit();
```

The default mode is `deferred`. The other modes are `immediate` and
`exclusive`. Construction and explicit completion throw `sqlite3_error` on
failure. If a failed commit leaves the transaction open, it can be retried,
rolled back explicitly, or rolled back at scope exit. The destructor is
`noexcept` and cannot report rollback errors.

The connection must outlive the guard. Keep transaction control on that
connection with the guard for its lifetime, and serialize access to the
connection when sharing it between threads. A second guard on the same
connection fails while a transaction is active.

## Building and testing

The header requires C++20. Building the project requires CMake 3.16 or later
and SQLite 3.8.7 or later with its development files installed.

```sh
cmake -S . -B build-header -DCMAKE_CXX_COMPILER=g++-14
cmake --build build-header
(cd build-header && ctest --output-on-failure)
```

To also test `import sqlite3;`, use CMake 3.28 or later, Ninja, and Clang
with `clang-scan-deps` available.

```sh
cmake -S . -B build-module -G Ninja -DCMAKE_CXX_COMPILER=clang++ \
  -DSQLITE3CPP_BUILD_MODULE=ON
cmake --build build-module
ctest --test-dir build-module --output-on-failure
```

The module reuses `include/sqlite3.hpp` and exports a subset of the C API,
the C++ overloads, and selected constants. CMake provides the
`sqlite3cpp_module` target during the build. Installation places the module
interface source at `share/sqlite3cpp/modules/sqlite3.cppm` so consumers can
compile it in their own builds.

## Installing without root access

Set the installation prefix to `$HOME/.local`. To also build and test the
module with Clang and libc++, install the libc++ development files first and
run the following commands.

```sh
cmake -S . -B build-module -G Ninja \
  -DCMAKE_CXX_COMPILER=clang++ \
  -DSQLITE3CPP_BUILD_MODULE=ON \
  -DCMAKE_CXX_FLAGS="-stdlib=libc++" \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$HOME/.local" \
  -DCMAKE_INSTALL_LIBDIR=lib
cmake --build build-module
ctest --test-dir build-module --output-on-failure
cmake --install build-module
```

To install from the header-only build, run
`cmake --install build-header --prefix "$HOME/.local"`. To place the
installation metadata under `lib`, configure that build with
`-DCMAKE_INSTALL_LIBDIR=lib`.

If your shell setup does not already search for packages in `$HOME/.local`,
run the following commands.

```sh
# User-local C/C++ development packages
export CMAKE_PREFIX_PATH="$HOME/.local${CMAKE_PREFIX_PATH:+:$CMAKE_PREFIX_PATH}"
export PKG_CONFIG_PATH="$HOME/.local/lib/pkgconfig:$HOME/.local/share/pkgconfig${PKG_CONFIG_PATH:+:$PKG_CONFIG_PATH}"
```

For interactive Bash sessions, add these lines to `~/.bashrc` so they apply in
new terminals. Run `source ~/.bashrc` to load the settings in the current
terminal. Use `pkg-config --modversion sqlite3cpp` to verify that the package
can be found.

## Using sqlite3cpp in another project

### C++20 module

Save this example as `module_example.cpp`. It prints `42`.

```cpp
#include <iostream>
import sqlite3;

int main() {
    auto db = sqlite3_open(":memory:");
    auto stmt = sqlite3_prepare_v2(db, "SELECT 42");

    if (sqlite3_step(stmt) != SQLITE_ROW)
        return 1;

    std::cout << sqlite3_column_int(stmt, 0) << '\n';
}
```

With the sqlite3cpp checkout in a `sqlite3cpp/` subdirectory, use this
`CMakeLists.txt`.

```cmake
cmake_minimum_required(VERSION 3.28)
project(module_example LANGUAGES CXX)

set(SQLITE3CPP_BUILD_MODULE ON)
add_subdirectory(sqlite3cpp)

add_executable(module_example module_example.cpp)
target_link_libraries(module_example PRIVATE sqlite3cpp_module)
```

```sh
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++
cmake --build build
./build/module_example
# 42
```

### Reading columns and preparing multiple statements

Call the column helpers while the statement is positioned on a row.
`sqlite3_column_string` returns an owning string, and
`sqlite3_column_string_view` borrows the UTF-8 bytes. Both return an empty
value for SQL NULL. Use `sqlite3_column_optional_string` to distinguish
SQL NULL from empty text. `sqlite3_column_blob_view` returns an optional span,
with a present empty span for a zero-length BLOB. Use `sqlite3_column_type`
before reading a column if you need its original SQLite type.

A view can be invalidated by stepping, resetting, or finalizing the statement,
or by requesting a different representation of the same column.

The full `sqlite3_prepare_v2(db, sql, bytes, &stmt, &tail)` overload writes
`tail` into the original SQL buffer. Keep that buffer alive while using
`tail` to prepare subsequent statements. The corresponding `prepare_v3`
overload is available with SQLite 3.20.0 and later.

### Running a script with cxx_execute

On Linux, install sqlite3cpp and make sure
`pkg-config --modversion sqlite3cpp` finds it. Put
[cxx_execute](https://github.com/Fabio3rs/cxx_execute) on `PATH` and use Clang
with its matching `clang-scan-deps`. When the script imports `sqlite3`,
`cxx_execute` automatically finds the installed `sqlite3.cppm` through the
`cxx_module_sqlite3` variable in `sqlite3cpp.pc`.

Configure `cxx_execute` to use a Clang and libc++ toolchain with support
for `import std`. Save as `query.cpp`.

```cpp
#!/usr/bin/env -S cxx_execute --standard c++23
import sqlite3;
import std;

int main() {
    auto db = sqlite3_open(":memory:");
    auto stmt = sqlite3_prepare_v2(db, "SELECT sqlite_version(), datetime('now')");
    if (sqlite3_step(stmt) != SQLITE_ROW)
        return 1;
    std::println("SQLite: {}", sqlite3_column_string_view(stmt, 0));
    std::println("Date: {}", sqlite3_column_string_view(stmt, 1));
}
```

```sh
chmod +x query.cpp
./query.cpp
```

### CMake

Add the installation prefix to `CMAKE_PREFIX_PATH` when configuring your project.

```cmake
find_package(sqlite3cpp CONFIG REQUIRED)
target_link_libraries(my_program PRIVATE sqlite3cpp::sqlite3cpp)
```

If the package was built with `SQLITE3CPP_BUILD_MODULE=ON`, CMake 3.28 or
later can consume its module through `sqlite3cpp::sqlite3cpp_module`.
Link that target and use `import sqlite3;` in the consumer source.

When using `add_subdirectory`, the build uses an existing `SQLite::SQLite3`
target if one is present. Set `SQLITE3CPP_SQLITE_TARGET` before
`add_subdirectory` to use an existing target with a different name. The
installed package resolves its dependency through `SQLite::SQLite3`.

### pkg-config

With `PKG_CONFIG_PATH` configured, compile the example as follows.

```sh
c++ -std=c++20 $(pkg-config --cflags sqlite3cpp) example.cpp \
  $(pkg-config --libs sqlite3cpp) -o example
```

Use `pkg-config --variable=cxx_module_sqlite3 sqlite3cpp` to find the installed
module interface source.

## Bindings and column views

The text binding overloads copy data by default. Pass `SQLITE_STATIC` to
borrow storage that stays valid until the parameter is rebound or the statement
is finalized. BLOB binding accepts a `std::span` of trivially copyable objects
and copies their bytes. An empty span binds a zero-length BLOB.

Use `sqlite3_column_string_view(stmt, column, view)` to check the SQLite result
code while borrowing the row. A successful SQL NULL produces a view with a
null data pointer. An empty SQL string produces a view with a non-null data
pointer and zero length. The owning string getters throw `std::bad_alloc` on
allocation failure.

## API coverage

Run `python3 tools/generate_api.py` after editing the rules for module exports,
numeric constants, or borrowed-handle overloads. The generated sections are
checked into the source tree. Use `--check` in CI and pass
`--report /path/to/sqlite3.h` to compare the module with a particular header.
The report counts declarations present in that header, including conditional
declarations. Availability can depend on how SQLite was compiled.

## Packaging

```sh
cpack --config build-header/CPackConfig.cmake -B build-header/packages
```

By default, CPack generates a `.tar.gz` archive (or a `.zip` on Windows) and a
SHA-256 checksum. The package contains the header, the module interface source,
and integration metadata. Consumers need to have SQLite installed.

## Directories

- `include/` contains the public header.
- `modules/` contains the module interface.
- `tests/` contains the smoke test for both interfaces.
- `cmake/` contains the installation metadata templates.

## License

This project is licensed under the [MIT License](LICENSE).
