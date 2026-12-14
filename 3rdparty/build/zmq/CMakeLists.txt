include(ExternalProject)

set(project zmq)
set(extra_build_deps "")
set(prefix ${CMAKE_CURRENT_BINARY_DIR})
set(instdir "${prefix}/instdir")

set(
    common_cmake_args
    -DENABLE_DRAFTS=YES -DBUILD_TESTS=NO -DZMQ_BUILD_TESTS=NO
    -DBUILD_SHARED=YES -DBUILD_STATIC=YES -DWITH_PERF_TOOL=NO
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

# We get the sources from git rather than downloading an archive
# in order to avoid a number of build issues still present in the
# latest release v4.2.5, one of them being:
# https://github.com/zeromq/libzmq/issues/3023
set(git_tag 6a5051fac3bb09db7e7772dcbdd591ee7ded1400)

ExternalProject_Add(
    ${project}
    DEPENDS ${extra_build_deps}
    GIT_REPOSITORY http://git.neokon.local:22580/root/libzmq.git
    GIT_TAG ${git_tag}
    GIT_PROGRESS YES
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

# This variable used by find_package(ZeroMQ)
set(ZeroMQ_DIR "${instdir}/CMake" PARENT_SCOPE)
