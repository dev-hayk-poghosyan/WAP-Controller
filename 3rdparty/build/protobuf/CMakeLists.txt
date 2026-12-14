include(ExternalProject)

set(project protobuf)
set(extra_build_deps "zlib abseil-cpp")
set(prefix ${CMAKE_CURRENT_BINARY_DIR})
set(instdir "${prefix}/instdir")

if ( MSVC )
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /wd4141") 
endif()

set(
    common_cmake_args
    -Dprotobuf_BUILD_TESTS=NO
    -Dprotobuf_MSVC_STATIC_RUNTIME=NO
    -Dprotobuf_WITH_ZLIB=YES
    -DABSL_PROPAGATE_CXX_STD=ON
    -DABSL_ENABLE_INSTALL=ON
    "-Dprotobuf_ABSL_PROVIDER=package"
    "-DZLIB_ROOT=${ZLIB_ROOT}"
    "-Dabsl_DIR=${absl_DIR}"
    "-DCMAKE_INSTALL_PREFIX=${instdir}"
     -G ${CMAKE_GENERATOR}
)

if(CMAKE_GENERATOR_PLATFORM)
    list(APPEND common_cmake_args -A ${CMAKE_GENERATOR_PLATFORM})
endif()

set(extra_build_commands "")
foreach(config RelWithDebInfo Debug Release)
    list(
        APPEND extra_build_commands
        COMMAND ${CMAKE_COMMAND} --fresh ${common_cmake_args} -DCMAKE_DEBUG_POSTFIX=d -DCMAKE_CXX_FLAGS=${CMAKE_CXX_FLAGS} -DCMAKE_BUILD_TYPE=${config} "<SOURCE_DIR><SOURCE_SUBDIR>"
        COMMAND ${CMAKE_COMMAND} --build . --config ${config}
        COMMAND ${CMAKE_COMMAND} --build . --target install  --config ${config}
    )
endforeach()

ExternalProject_Add(
    ${project}
    DEPENDS zlib abseil-cpp
    URL http://dev.neokon.local:2506/ci/3rdparty/protobuf/protobuf-29.3.tar.gz
    URL_HASH SHA256=008a11cc56f9b96679b4c285fd05f46d317d685be3ab524b2a310be0fbad987e 
    PREFIX ${prefix}
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ${CMAKE_COMMAND} -E echo "Building project '${project}'"
    ${extra_build_commands}
    INSTALL_COMMAND ${CMAKE_COMMAND} -E echo "Project '${project}' was built and installed"
    USES_TERMINAL_DOWNLOAD YES
    USES_TERMINAL_BUILD YES
    USES_TERMINAL_INSTALL YES
)

# This variable is used by find_package(protobuf)
set(utf8_range_DIR "${instdir}/lib/cmake/utf8_range" PARENT_SCOPE)
set(protobuf_DIR "${instdir}/lib/cmake/protobuf" PARENT_SCOPE)
