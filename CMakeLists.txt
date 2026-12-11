cmake_minimum_required(VERSION 3.16)
project(sqlite3cpp VERSION 0.1.0 DESCRIPTION "C++20 RAII wrappers for SQLite" LANGUAGES CXX)

include(GNUInstallDirs)

option(ENABLE_TESTS "Build the smoke tests" ON)
option(ENABLE_SANITIZERS "Enable address and undefined behavior sanitizers in tests" OFF)
option(SQLITE3CPP_BUILD_MODULE "Build the optional C++20 module" OFF)

find_package(SQLite3 3.8.7 REQUIRED)

add_library(sqlite3cpp INTERFACE)
add_library(sqlite3cpp::sqlite3cpp ALIAS sqlite3cpp)
target_compile_features(sqlite3cpp INTERFACE cxx_std_20)
target_include_directories(sqlite3cpp INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_link_libraries(sqlite3cpp INTERFACE SQLite::SQLite3)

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
