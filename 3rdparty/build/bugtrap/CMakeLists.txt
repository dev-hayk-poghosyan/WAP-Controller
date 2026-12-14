include(ExternalProject)

set(project BugTrap)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})

if (MSVC)
    # NOTE(vsemenov): to be researched:
    # MSVC Multithreaded Exception handling expected (passthrough to parent thread)
else()
    # NOTE(vsemenov): to be researched:
    # gcc/clang may behave differently (could std::terminate() when Exception leaves thread)
    message(FATAL_ERROR "Unsupported compiler. Only Visual Studio is currently supported.")
endif()

ExternalProject_Add(
    ${project}
    URL http://dev.neokon.local:2506/ci/3rdparty/BugTrap/BugTrap-1.4.9.zip
    URL_HASH MD5=098e3354bc22edf058084869640cb9dd
    PREFIX ${prefix}
    UPDATE_COMMAND ""
    BUILD_IN_SOURCE 0
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
    INSTALL_COMMAND ""
    USES_TERMINAL_DOWNLOAD 1
    USES_TERMINAL_CONFIGURE 0
    USES_TERMINAL_BUILD 0
    USES_TERMINAL_INSTALL 0
)

# We use these variables ourselves.
set(BugTrap_DIR "${prefix}/src/${project}" PARENT_SCOPE)
