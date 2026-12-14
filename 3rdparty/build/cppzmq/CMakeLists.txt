include(ExternalProject)

set(project cppzmq)
set(extra_build_deps zmq)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})
set(instdir "${prefix}/instdir")

set(
    common_cmake_args
     "-DZeroMQ_DIR=${ZeroMQ_DIR}" "-DCMAKE_INSTALL_PREFIX=${instdir}"
     -DENABLE_DRAFTS=YES -DCPPZMQ_BUILD_TESTS=NO
     -G ${CMAKE_GENERATOR}
)

if(CMAKE_GENERATOR_PLATFORM)
    list(APPEND common_cmake_args -A ${CMAKE_GENERATOR_PLATFORM})
endif()

# This library is header-only, yet we want to "make install", so we
# still do a "Debug" build.

set(extra_build_commands "")
foreach(config Debug)
    list(
        APPEND extra_build_commands
        COMMAND ${CMAKE_COMMAND} ${common_cmake_args}
            -DCMAKE_BUILD_TYPE=${config} "<SOURCE_DIR><SOURCE_SUBDIR>"
        COMMAND ${CMAKE_COMMAND} --build . --config ${config}
        COMMAND ${CMAKE_COMMAND} --build . --config ${config} --target install
    )
endforeach()

set(git_tag 213da0b04ae3b4d846c9abc46bab87f86bfb9cf4)

ExternalProject_Add(
    ${project}
    DEPENDS ${extra_build_deps}
    GIT_REPOSITORY http://git.neokon.local:22580/root/cppzmq.git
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

# This variable is used by find_package(cppzmq)
set(cppzmq_DIR "${instdir}/share/cmake/cppzmq" PARENT_SCOPE)
