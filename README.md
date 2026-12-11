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

### CMake

Add the installation prefix to `CMAKE_PREFIX_PATH` when configuring your project.

```cmake
find_package(sqlite3cpp CONFIG REQUIRED)
target_link_libraries(my_program PRIVATE sqlite3cpp::sqlite3cpp)
```

### pkg-config

With `PKG_CONFIG_PATH` configured, compile the example as follows.

```sh
c++ -std=c++20 $(pkg-config --cflags sqlite3cpp) example.cpp \
  $(pkg-config --libs sqlite3cpp) -o example
```

Use `pkg-config --variable=cxx_module_sqlite3 sqlite3cpp` to find the installed
module interface source.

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
