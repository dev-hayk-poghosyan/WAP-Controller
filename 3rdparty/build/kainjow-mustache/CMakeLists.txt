include(ExternalProject)

set(project kainjow-mustache)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})

set(git_tag cd4f62a007fe4a618661a26f21630d03bcdd3c71)

# csv-parser is a header-only library, so we don't build it.

ExternalProject_Add(
    ${project}
    GIT_REPOSITORY http://git.neokon.local:22580/root2/kainjow-mustache.git
    GIT_TAG ${git_tag}
    GIT_PROGRESS 1
    PREFIX ${prefix}
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
    UPDATE_COMMAND ""
    INSTALL_COMMAND ""
    USES_TERMINAL_DOWNLOAD 1
    USES_TERMINAL_CONFIGURE 1
    USES_TERMINAL_BUILD 1
    USES_TERMINAL_INSTALL 1
)

# We use this variable ourselves.
set(KAINJOW_MUSTACHE_INCLUDE_DIR "${prefix}/src/${project}" PARENT_SCOPE)
