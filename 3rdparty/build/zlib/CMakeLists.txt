include(ExternalProject)

set(project zlib)
set(extra_build_deps "")
set(prefix ${CMAKE_CURRENT_BINARY_DIR})
set(instdir "${prefix}/instdir")

set(
    common_cmake_args
     "-DCMAKE_INSTALL_PREFIX=${instdir}"
     -G ${CMAKE_GENERATOR}
)

if(CMAKE_GENERATOR_PLATFORM)
    list(APPEND common_cmake_args -A ${CMAKE_GENERATOR_PLATFORM})
endif()

set(extra_build_commands "")
foreach(config Debug RelWithDebInfo)
    list(
        APPEND extra_build_commands
        COMMAND ${CMAKE_COMMAND} ${common_cmake_args}
            -DCMAKE_BUILD_TYPE=${config} "<SOURCE_DIR><SOURCE_SUBDIR>"
        COMMAND ${CMAKE_COMMAND} --build . --config ${config}
        COMMAND ${CMAKE_COMMAND} --build . --config ${config} --target install
    )
endforeach()

ExternalProject_Add(
    ${project}
    DEPENDS ${extra_build_deps}
    URL http://dev.neokon.local:2506/ci/3rdparty/zlib/zlib-1.2.11.tar.gz
    URL_HASH SHA256=c3e5e9fdd5004dcb542feda5ee4f0ff0744628baf8ed2dd5d66f8ca1197cb1a1
    PREFIX ${prefix}
    UPDATE_COMMAND ""
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ${CMAKE_COMMAND} -E echo "Building project '${project}'"
    ${extra_build_commands}
    INSTALL_COMMAND ${CMAKE_COMMAND} -E echo "Project '${project}' was built and instlled"
    USES_TERMINAL_DOWNLOAD YES
    USES_TERMINAL_BUILD YES
    USES_TERMINAL_INSTALL YES
)

# This variable is used by find_package(ZLIB)
set(ZLIB_ROOT ${instdir} PARENT_SCOPE)
