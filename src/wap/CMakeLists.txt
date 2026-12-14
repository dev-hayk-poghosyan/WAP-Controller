set(wap_resource_files ../../res/wap.qrc)
source_group("Resources" FILES ${wap_resource_files})

qt5_add_resources(wap_resource_cpp_sources ${wap_resource_files})
add_library(wap_resources SHARED ${wap_resource_cpp_sources} ${wap_resource_files})
target_link_libraries(wap_resources Qt5::Core)
set_property(TARGET wap_resources PROPERTY WINDOWS_EXPORT_ALL_SYMBOLS true)
set_target_properties(wap_resources PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

add_executable(
    wap_controller WIN32
    ControllerMain.cpp
    WapController.cpp WapController.h
    WapConfiguration.cpp WapConfiguration.h

    ../neokon-shared/TrainControls/ControlPanelSerialization.cpp
    ../neokon-shared/TrainControls/ControlPanelSerialization.h
    
    ../Logger.cpp
    ../Logger.h

    ../../data/wap.xml
)

target_include_directories(wap_controller PRIVATE wap)
target_link_libraries(wap_controller common wap_resources)
