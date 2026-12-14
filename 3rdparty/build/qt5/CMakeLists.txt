include(ExternalProject)

set(BUILD_QT_CHARTS YES)
set(BUILD_QT_IMAGEFORMATS YES)
set(BUILD_QT_SVG YES)
set(BUILD_QT_3D NO)

set(extra_build_deps jom-binary)
set(prefix ${CMAKE_CURRENT_BINARY_DIR})
set(instdir "${prefix}/instdir")

set(BUILD_TOOL "${JOM_BINARY_DIR}/jom${CMAKE_EXECUTABLE_SUFFIX}")

ExternalProject_Add(
    qtbase
    DEPENDS ${extra_build_deps}
    URL http://dev.neokon.local:2506/ci/3rdparty/qt5/qtbase-everywhere-src-5.15.2.tar.xz
    URL_HASH MD5=0eb522ff6c2194f9690cbdcd5b33e803
    PREFIX ${prefix}
    UPDATE_COMMAND ""
    BUILD_IN_SOURCE 1
    CONFIGURE_COMMAND configure.bat -prefix ${instdir}
        -debug-and-release -shared -force-debug-info -no-openssl -opengl desktop
        -nomake examples -nomake tests -opensource -confirm-license
    BUILD_COMMAND ${BUILD_TOOL}
    INSTALL_COMMAND ${BUILD_TOOL} install
    BUILD_BYPRODUCTS ""
    USES_TERMINAL_DOWNLOAD 1
    USES_TERMINAL_CONFIGURE 1
    USES_TERMINAL_BUILD 1
    USES_TERMINAL_INSTALL 1
)

ExternalProject_Add(
    qttools
    DEPENDS qtbase ${extra_build_deps}
    URL http://dev.neokon.local:2506/ci/3rdparty/qt5/qttools-everywhere-src-5.15.2.tar.xz
    URL_HASH MD5=739403634e1326a3d52902a835015a4b
    PREFIX ${prefix}
    UPDATE_COMMAND ""
    BUILD_IN_SOURCE 1
    CONFIGURE_COMMAND "${instdir}/bin/qmake.exe" -makefile
        # -after "CONFIG += release force_debug_info" # Doesn't work due to QTBUG-55499
        qttools.pro
    BUILD_COMMAND ${BUILD_TOOL}
    INSTALL_COMMAND ${BUILD_TOOL} install
    BUILD_BYPRODUCTS ""
    USES_TERMINAL_DOWNLOAD 1
    USES_TERMINAL_CONFIGURE 1
    USES_TERMINAL_BUILD 1
    USES_TERMINAL_INSTALL 1
)

ExternalProject_Add(
    qttranslations
    DEPENDS qttools ${extra_build_deps}
    URL http://dev.neokon.local:2506/ci/3rdparty/qt5/qttranslations-everywhere-src-5.15.2.tar.xz
    URL_HASH MD5=9b66cdb64402e8fd9e843f8a7120abb1
    PREFIX ${prefix}
    UPDATE_COMMAND ""
    BUILD_IN_SOURCE 1
    CONFIGURE_COMMAND "${instdir}/bin/qmake.exe" -makefile qttranslations.pro
    BUILD_COMMAND ${BUILD_TOOL}
    INSTALL_COMMAND ${BUILD_TOOL} install
    BUILD_BYPRODUCTS ""
    USES_TERMINAL_DOWNLOAD 1
    USES_TERMINAL_CONFIGURE 1
    USES_TERMINAL_BUILD 1
    USES_TERMINAL_INSTALL 1
)

ExternalProject_Add(
    qtmultimedia
    DEPENDS qtbase ${extra_build_deps}
    URL http://dev.neokon.local:2506/ci/3rdparty/qt5/qtmultimedia-everywhere-src-5.15.2.tar.xz
    URL_HASH MD5=591e3c3322742eaf76bc6f91dce59e42
    PREFIX ${prefix}
    UPDATE_COMMAND ""
    BUILD_IN_SOURCE 1
    CONFIGURE_COMMAND "${instdir}/bin/qmake.exe" -makefile qtmultimedia.pro
    BUILD_COMMAND ${BUILD_TOOL}
    INSTALL_COMMAND ${BUILD_TOOL} install
    BUILD_BYPRODUCTS ""
    USES_TERMINAL_DOWNLOAD 1
    USES_TERMINAL_CONFIGURE 1
    USES_TERMINAL_BUILD 1
    USES_TERMINAL_INSTALL 1
)

if(BUILD_QT_CHARTS)
    ExternalProject_Add(
        qtcharts
        DEPENDS qtbase ${extra_build_deps}
        URL http://dev.neokon.local:2506/ci/3rdparty/qt5/qtcharts-everywhere-src-5.15.2.tar.xz
        URL_HASH MD5=396fe36ef2af15cee94c31e3f8d50975
        PREFIX ${prefix}
        UPDATE_COMMAND ""
        BUILD_IN_SOURCE 1
        CONFIGURE_COMMAND "${instdir}/bin/qmake.exe" -makefile qtcharts.pro
        BUILD_COMMAND ${BUILD_TOOL}
        INSTALL_COMMAND ${BUILD_TOOL} install
        BUILD_BYPRODUCTS ""
        USES_TERMINAL_DOWNLOAD 1
        USES_TERMINAL_CONFIGURE 1
        USES_TERMINAL_BUILD 1
        USES_TERMINAL_INSTALL 1
    )
endif()

if(BUILD_QT_IMAGEFORMATS)
    ExternalProject_Add(
        qtimageformats
        DEPENDS qtbase ${extra_build_deps}
        URL http://dev.neokon.local:2506/ci/3rdparty/qt5/qtimageformats-everywhere-src-5.15.2.tar.xz
        URL_HASH MD5=9a8b87ef1b02d1c719a68b31df3259ad
        PREFIX ${prefix}
        UPDATE_COMMAND ""
        BUILD_IN_SOURCE 1
        CONFIGURE_COMMAND "${instdir}/bin/qmake.exe" -makefile qtimageformats.pro
        BUILD_COMMAND ${BUILD_TOOL}
        INSTALL_COMMAND ${BUILD_TOOL} install
        BUILD_BYPRODUCTS ""
        USES_TERMINAL_DOWNLOAD 1
        USES_TERMINAL_CONFIGURE 1
        USES_TERMINAL_BUILD 1
        USES_TERMINAL_INSTALL 1
    )
endif()

if(BUILD_QT_SVG)
    ExternalProject_Add(
        qtsgv
        DEPENDS qtbase ${extra_build_deps}
        URL http://dev.neokon.local:2506/ci/3rdparty/qt5/qtsvg-everywhere-src-5.15.2.tar.xz

        PREFIX ${prefix}
        UPDATE_COMMAND ""
        BUILD_IN_SOURCE 1
        CONFIGURE_COMMAND "${instdir}/bin/qmake.exe" -makefile qtsvg.pro
        BUILD_COMMAND ${BUILD_TOOL}
        INSTALL_COMMAND ${BUILD_TOOL} install
        BUILD_BYPRODUCTS ""
        USES_TERMINAL_DOWNLOAD 1
        USES_TERMINAL_CONFIGURE 1
        USES_TERMINAL_BUILD 1
        USES_TERMINAL_INSTALL 1
    )
endif()

if(BUILD_QT_3D)
    ExternalProject_Add(
        qt3d
        DEPENDS qtbase qttools ${extra_build_deps}
        URL http://dev.neokon.local:2506/ci/3rdparty/qt5/qt3d-everywhere-src-5.15.2.tar.xz
        URL_HASH MD5=ccec3953acbff60829602cf0e1c80ee1
        PREFIX ${prefix}
        UPDATE_COMMAND ""
        BUILD_IN_SOURCE 1
        CONFIGURE_COMMAND "${instdir}/bin/qmake.exe" -makefile qt3d.pro
        BUILD_COMMAND ${BUILD_TOOL}
        INSTALL_COMMAND ${BUILD_TOOL} install
        BUILD_BYPRODUCTS ""
        USES_TERMINAL_DOWNLOAD 1
        USES_TERMINAL_CONFIGURE 1
        USES_TERMINAL_BUILD 1
        USES_TERMINAL_INSTALL 1
    )
endif()

# This variable is used by find_package(Qt5)
set(Qt5_DIR "${instdir}/lib/cmake/Qt5" PARENT_SCOPE)
