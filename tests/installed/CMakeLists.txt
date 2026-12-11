cmake_minimum_required(VERSION 3.28)
project(sqlite3cpp_installed_test LANGUAGES CXX)

find_package(sqlite3cpp CONFIG REQUIRED PATHS "${test_prefix}" NO_DEFAULT_PATH)
add_executable(installed_consumer main.cpp header.cpp)
target_link_libraries(installed_consumer PRIVATE sqlite3cpp::sqlite3cpp_module)
if(test_sanitizers AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_link_options(installed_consumer PRIVATE -fsanitize=address,undefined)
endif()

enable_testing()
add_test(NAME installed_consumer COMMAND installed_consumer)
