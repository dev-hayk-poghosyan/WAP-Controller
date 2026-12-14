include(ExternalProject)

set(project pugixml)
set(extra_build_deps "")
set(prefix ${CMAKE_CURRENT_BINARY_DIR})
set(instdir "${prefix}/instdir")

set(
    common_cmake_args
    -DPUGIXML_USE_POSTFIX=ON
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

# v1.13 is the latest release at the time of importing the project.
set(git_tag "v1.13")

ExternalProject_Add(
    ${project}
    DEPENDS ${extra_build_deps}
    GIT_REPOSITORY http://git.neokon.local:22580/root/pugixml.git
    GIT_TAG ${git_tag}
    GIT_PROGRESS YES
    PREFIX ${prefix}
    UPDATE_COMMAND ""
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ${CMAKE_COMMAND} -E echo "Building project '${project}'"
    ${extra_build_commands}
    INSTALL_COMMAND ${CMAKE_COMMAND} -E echo "Project '${project}' was built and installed"
    USES_TERMINAL_DOWNLOAD YES
    USES_TERMINAL_BUILD YES
    USES_TERMINAL_INSTALL YES
)

# This variable used by find_package(pugixml)
set(pugixml_DIR "${instdir}/lib/cmake/pugixml" PARENT_SCOPE)
