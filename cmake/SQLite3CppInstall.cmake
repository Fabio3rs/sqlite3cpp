include(CMakePackageConfigHelpers)

set(package_cmake_dir "${CMAKE_INSTALL_LIBDIR}/cmake/sqlite3cpp")
configure_package_config_file(cmake/sqlite3cppConfig.cmake.in
    "${CMAKE_CURRENT_BINARY_DIR}/sqlite3cppConfig.cmake"
    INSTALL_DESTINATION "${package_cmake_dir}")
if(NOT TARGET sqlite3cpp_module)
    set(package_architecture_option ARCH_INDEPENDENT)
endif()
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/sqlite3cppConfigVersion.cmake"
    COMPATIBILITY SameMinorVersion
    ${package_architecture_option})

set(pc_dir "${CMAKE_INSTALL_LIBDIR}/pkgconfig")
set(module_dir "${CMAKE_INSTALL_DATADIR}/sqlite3cpp/modules")
set(pc_prefix "${CMAKE_INSTALL_PREFIX}")
if(NOT IS_ABSOLUTE "${pc_dir}")
    file(RELATIVE_PATH pc_up "${CMAKE_INSTALL_PREFIX}/${pc_dir}" "${CMAKE_INSTALL_PREFIX}")
    string(REGEX REPLACE "/$" "" pc_up "${pc_up}")
    set(pc_prefix "\${pcfiledir}/${pc_up}")
endif()

set(pc_includedir "${CMAKE_INSTALL_INCLUDEDIR}")
if(NOT IS_ABSOLUTE "${pc_includedir}")
    set(pc_includedir "\${prefix}/${pc_includedir}")
endif()
set(pc_module_dir "${module_dir}")
if(NOT IS_ABSOLUTE "${pc_module_dir}")
    set(pc_module_dir "\${prefix}/${pc_module_dir}")
endif()
configure_file(cmake/sqlite3cpp.pc.in sqlite3cpp.pc @ONLY)

install(TARGETS sqlite3cpp EXPORT sqlite3cppTargets)
install(EXPORT sqlite3cppTargets NAMESPACE sqlite3cpp:: DESTINATION "${package_cmake_dir}")
if(TARGET sqlite3cpp_module)
    install(TARGETS sqlite3cpp_module EXPORT sqlite3cppModuleTargets
        FILE_SET CXX_MODULES DESTINATION "${module_dir}")
    install(EXPORT sqlite3cppModuleTargets NAMESPACE sqlite3cpp::
        DESTINATION "${package_cmake_dir}" CXX_MODULES_DIRECTORY cxx-modules)
else()
    install(FILES modules/sqlite3.cppm DESTINATION "${module_dir}")
endif()
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/sqlite3cppConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/sqlite3cppConfigVersion.cmake"
    DESTINATION "${package_cmake_dir}")
install(FILES include/sqlite3.hpp DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}")
install(FILES "${CMAKE_CURRENT_BINARY_DIR}/sqlite3cpp.pc"
    DESTINATION "${pc_dir}")
install(FILES README.md DESTINATION "${CMAKE_INSTALL_DOCDIR}")
