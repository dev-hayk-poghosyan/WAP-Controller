include(ExternalProject)

set(project glm)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})

# GLM is a header-only library, so we don't build it.

ExternalProject_Add(
    ${project}
    URL http://dev.neokon.local:2506/ci/3rdparty/glm/glm-0.9.9.8.7z
    URL_HASH SHA1=bd3c8ee33854af95700e210aebf9c4d8f33f7552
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
set(GLM_INCLUDE_DIR "${prefix}/src/${project}" PARENT_SCOPE)
