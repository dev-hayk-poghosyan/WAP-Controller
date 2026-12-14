include(ExternalProject)

set(project nanoflann)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})

set(git_tag 0c8d2f8b6edeaa53b27e5a81d79676eea6511993)

# nanoflann is a header-only library, so we don't build it.

ExternalProject_Add(
    ${project} 
    GIT_REPOSITORY http://git.neokon.local:22580/root/nanoflann.git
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
set(NANOFLANN_INCLUDE_DIR "${prefix}/src/${project}/include" PARENT_SCOPE)
