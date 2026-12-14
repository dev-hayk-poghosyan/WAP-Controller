include(ExternalProject)

set(project jom-binary)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})

ExternalProject_Add(
    ${project}
    URL http://dev.neokon.local:2506/ci/3rdparty/jom-binary/jom_1_1_3.zip
    URL_HASH MD5=f960efa8dc1e99df088d32bc1bc2157c
    PREFIX ${prefix}
    CONFIGURE_COMMAND ""
    BUILD_COMMAND ""
    UPDATE_COMMAND ""
    INSTALL_COMMAND ""
    USES_TERMINAL_DOWNLOAD YES
)

# We use this variable ourselves.
set(JOM_BINARY_DIR "${prefix}/src/${project}" PARENT_SCOPE)
