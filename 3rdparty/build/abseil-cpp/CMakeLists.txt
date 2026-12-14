include(ExternalProject)

set(project abseil-cpp)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})
set(instdir "${prefix}/instdir")

if ( MSVC )
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /wd4141") 
endif()

set(
    common_cmake_args
    -DABSL_PROPAGATE_CXX_STD=ON
    -DABSL_ENABLE_INSTALL=ON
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
    URL http://dev.neokon.local:2506/ci/3rdparty/protobuf/abseil-cpp-20240722.0.tar.gz
    URL_HASH SHA256=f50e5ac311a81382da7fa75b97310e4b9006474f9560ac46f54a9967f07d4ae3 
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
set(absl_DIR "${instdir}/lib/cmake/absl" PARENT_SCOPE)
