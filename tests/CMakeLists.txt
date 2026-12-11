add_executable(sqlite3cpp_tests
    test.cpp
)

target_link_libraries(sqlite3cpp_tests PRIVATE
    sqlite3cpp_lib
    GTest::GTest GTest::Main
)

gtest_discover_tests(sqlite3cpp_tests)
