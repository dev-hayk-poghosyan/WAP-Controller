include(ExternalProject)

set(project ffmpeg)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})

ExternalProject_Add(
    ${project} 
    URL http://dev.neokon.local:2506/ci/3rdparty/ffmpeg/ffmpeg-4.4-full_build.7z
    #URL_HASH SHA256= # No hash, as this file will be changing They don't store historical releases.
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
set(FFMPEG_BIN_DIR "${prefix}/src/${project}/bin" PARENT_SCOPE)
