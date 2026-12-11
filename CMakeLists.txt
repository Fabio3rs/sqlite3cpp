cmake_minimum_required(VERSION 3.16)
project(sqlite3cpp VERSION 0.1.0 DESCRIPTION "C++20 RAII wrappers for SQLite" LANGUAGES CXX)

include(GNUInstallDirs)

option(ENABLE_TESTS "Build the smoke tests" ON)
option(ENABLE_SANITIZERS "Enable address and undefined behavior sanitizers in tests" OFF)
option(SQLITE3CPP_BUILD_MODULE "Build the optional C++20 module" OFF)

set(SQLITE3CPP_SQLITE_TARGET "SQLite::SQLite3" CACHE STRING "Existing SQLite target to link")
if(SQLITE3CPP_SQLITE_TARGET STREQUAL "SQLite::SQLite3" AND NOT TARGET SQLite::SQLite3)
    find_package(SQLite3 3.8.7 REQUIRED)
endif()
if(NOT TARGET "${SQLITE3CPP_SQLITE_TARGET}")
    message(FATAL_ERROR "SQLite target '${SQLITE3CPP_SQLITE_TARGET}' does not exist")
endif()

add_library(sqlite3cpp INTERFACE)
add_library(sqlite3cpp::sqlite3cpp ALIAS sqlite3cpp)
target_compile_features(sqlite3cpp INTERFACE cxx_std_20)
target_include_directories(sqlite3cpp INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_link_libraries(sqlite3cpp INTERFACE
    "$<BUILD_INTERFACE:${SQLITE3CPP_SQLITE_TARGET}>"
    "$<INSTALL_INTERFACE:SQLite::SQLite3>")

if(SQLITE3CPP_BUILD_MODULE)
    if(CMAKE_VERSION VERSION_LESS 3.28)
        message(FATAL_ERROR "SQLITE3CPP_BUILD_MODULE requires CMake 3.28 or newer")
    endif()
    add_library(sqlite3cpp_module STATIC)
    target_sources(sqlite3cpp_module PUBLIC
        FILE_SET CXX_MODULES BASE_DIRS modules FILES modules/sqlite3.cppm)
    target_link_libraries(sqlite3cpp_module PUBLIC sqlite3cpp)
endif()

if(ENABLE_TESTS)
    enable_testing()
    add_executable(sqlite3cpp_smoke tests/smoke.cpp)
    target_link_libraries(sqlite3cpp_smoke PRIVATE sqlite3cpp)
    add_test(NAME sqlite3cpp.header COMMAND sqlite3cpp_smoke)

    if(SQLITE3CPP_BUILD_MODULE)
        add_executable(sqlite3cpp_module_smoke tests/smoke.cpp)
        set_property(TARGET sqlite3cpp_module_smoke PROPERTY CXX_SCAN_FOR_MODULES ON)
        target_compile_definitions(sqlite3cpp_module_smoke PRIVATE USE_MODULE)
        target_link_libraries(sqlite3cpp_module_smoke PRIVATE sqlite3cpp_module)
        add_test(NAME sqlite3cpp.module COMMAND sqlite3cpp_module_smoke)
        # The installed package resolves SQLite independently of a custom build-tree target.
        if(SQLite3_FOUND AND NOT IS_ABSOLUTE "${CMAKE_INSTALL_BINDIR}" AND
           NOT IS_ABSOLUTE "${CMAKE_INSTALL_LIBDIR}" AND
           NOT IS_ABSOLUTE "${CMAKE_INSTALL_INCLUDEDIR}" AND
           NOT IS_ABSOLUTE "${CMAKE_INSTALL_DATADIR}" AND
           NOT IS_ABSOLUTE "${CMAKE_INSTALL_DOCDIR}")
            add_test(NAME sqlite3cpp.installed COMMAND "${CMAKE_COMMAND}"
                "-Dproject_binary=${PROJECT_BINARY_DIR}"
                "-Dtest_binary=${PROJECT_BINARY_DIR}/installed-test/$<CONFIG>"
                "-Dtest_config=$<CONFIG>"
                "-Dtest_generator=${CMAKE_GENERATOR}"
                "-Dtest_platform=${CMAKE_GENERATOR_PLATFORM}"
                "-Dtest_toolset=${CMAKE_GENERATOR_TOOLSET}"
                "-Dtest_toolchain=${CMAKE_TOOLCHAIN_FILE}"
                "-Dtest_compiler=${CMAKE_CXX_COMPILER}"
                "-Dtest_flags=${CMAKE_CXX_FLAGS}"
                "-Dtest_sanitizers=${ENABLE_SANITIZERS}"
                "-Dtest_sqlite_include=${SQLite3_INCLUDE_DIR}"
                "-Dtest_sqlite_library=${SQLite3_LIBRARY}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/installed/run.cmake")
        endif()
    endif()

    if(SQLite3_VERSION VERSION_GREATER_EQUAL 3.8.11)
        target_compile_definitions(sqlite3cpp_smoke PRIVATE TEST_OWNED_VALUE)
        if(SQLITE3CPP_BUILD_MODULE)
            target_compile_definitions(sqlite3cpp_module_smoke PRIVATE TEST_OWNED_VALUE)
        endif()
    endif()
    if(SQLite3_VERSION VERSION_GREATER_EQUAL 3.20)
        target_compile_definitions(sqlite3cpp_smoke PRIVATE TEST_PREPARE_V3)
        if(SQLITE3CPP_BUILD_MODULE)
            target_compile_definitions(sqlite3cpp_module_smoke PRIVATE TEST_PREPARE_V3)
        endif()
    endif()
endif()

if(ENABLE_SANITIZERS AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target sqlite3cpp_smoke sqlite3cpp_module_smoke sqlite3cpp_module)
        if(TARGET ${target})
            target_compile_options(${target} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
            target_link_options(${target} PRIVATE -fsanitize=address,undefined)
        endif()
    endforeach()
endif()

include(cmake/SQLite3CppInstall.cmake)
if(CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
    include(cmake/SQLite3CppPackaging.cmake)
endif()
