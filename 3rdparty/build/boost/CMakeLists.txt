include(ExternalProject)

set(project boost)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})

if (MSVC)
    # When MSVC_TOOLSET_VERSION is "141", we want toolset to be "msvc-14.1"
    string(REGEX REPLACE "([0-9]+)([0-9])" "msvc-\\1.\\2" toolset ${MSVC_TOOLSET_VERSION})
else()
    message(FATAL_ERROR "Unsupported compiler. Only Visual Studio is currently supported.")
endif()

math(EXPR ptr_bits "${CMAKE_SIZEOF_VOID_P} * 8")

if (WIN32)
    set(configure_cmd bootstrap.bat)
else()
    set(configure_cmd bootstrap.sh)
endif()

set(build_cmd
    b2 --with-system --with-thread --with-atomic --with-filesystem --with-date_time
    --with-regex --with-program_options --with-stacktrace
    toolset=${toolset} threading=multi link=static variant=debug,release
    address-model=${ptr_bits}
    stage
)

set(version 1.86.0)

ExternalProject_Add(
    ${project}
    URL http://dev.neokon.local:2506/ci/3rdparty/boost/boost_1_86_0.7z
    URL_HASH SHA256=413ee9d5754d0ac5994a3bf70c3b5606b10f33824fdd56cf04d425f2fc6bb8ce
    PREFIX ${prefix}
    UPDATE_COMMAND ""
    BUILD_IN_SOURCE 1
    CONFIGURE_COMMAND ${configure_cmd}
    BUILD_COMMAND ${build_cmd}
    INSTALL_COMMAND ""
    USES_TERMINAL_DOWNLOAD 1
    USES_TERMINAL_CONFIGURE 1
    USES_TERMINAL_BUILD 1
    USES_TERMINAL_INSTALL 1
)

# This variable is used by find_package(Boost)
set(Boost_DIR "${prefix}/src/${project}/stage/lib/cmake/Boost-${version}" PARENT_SCOPE)
