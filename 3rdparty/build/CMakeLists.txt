cmake_minimum_required(VERSION 3.11.1)

project("RailroadControl Dependencies")

if(POLICY CMP0135)
	cmake_policy(SET CMP0135 NEW)
	set(CMAKE_POLICY_DEFAULT_CMP0135 NEW)
endif()

if (CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_CONFIGURATION_TYPES DebugAndRelease)
    set(CMAKE_CONFIGURATION_TYPES "${CMAKE_CONFIGURATION_TYPES}"
        CACHE STRING "Build Configurations" FORCE)
endif()

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "This project requires a 64-bit configuration.")
endif()

# Order is important here, if there are inter-dependencies between projects.
add_subdirectory(bugtrap)
add_subdirectory(jom-binary)
add_subdirectory(qt5)
add_subdirectory(boost)
add_subdirectory(zmq)
add_subdirectory(cppzmq)
add_subdirectory(glm)
add_subdirectory(nanoflann)
add_subdirectory(csv-parser)
add_subdirectory(kainjow-mustache)
add_subdirectory(zlib)
add_subdirectory(abseil-cpp)
add_subdirectory(protobuf)
add_subdirectory(ffmpeg)
add_subdirectory(pugixml)

configure_file("railroad-control-deps.cmake.in" "${CMAKE_BINARY_DIR}/railroad-control-deps.cmake")
