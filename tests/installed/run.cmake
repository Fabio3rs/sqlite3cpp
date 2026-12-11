set(test_prefix "${test_binary}/prefix")
set(consumer_build "${test_binary}/build")

execute_process(COMMAND "${CMAKE_COMMAND}" --install "${project_binary}"
    --prefix "${test_prefix}" --config "${test_config}"
    COMMAND_ERROR_IS_FATAL ANY)

set(generator_args -G "${test_generator}")
if(test_platform)
    list(APPEND generator_args -A "${test_platform}")
endif()
if(test_toolset)
    list(APPEND generator_args -T "${test_toolset}")
endif()
if(test_toolchain)
    list(APPEND generator_args "-DCMAKE_TOOLCHAIN_FILE=${test_toolchain}")
endif()

execute_process(COMMAND "${CMAKE_COMMAND}"
    -S "${CMAKE_CURRENT_LIST_DIR}" -B "${consumer_build}" ${generator_args}
    "-DCMAKE_CXX_COMPILER=${test_compiler}" "-DCMAKE_CXX_FLAGS=${test_flags}"
    "-DCMAKE_BUILD_TYPE=${test_config}" "-Dtest_prefix=${test_prefix}"
    "-Dtest_sanitizers=${test_sanitizers}"
    "-DSQLite3_INCLUDE_DIR=${test_sqlite_include}"
    "-DSQLite3_LIBRARY=${test_sqlite_library}"
    COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_COMMAND}" --build "${consumer_build}" --config "${test_config}"
    COMMAND_ERROR_IS_FATAL ANY)
execute_process(COMMAND "${CMAKE_CTEST_COMMAND}" --test-dir "${consumer_build}"
    -C "${test_config}" --output-on-failure
    COMMAND_ERROR_IS_FATAL ANY)
