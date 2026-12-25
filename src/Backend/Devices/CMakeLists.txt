set(Devices_SOURCES
    Webcam.cpp
    Mouse.cpp
)

add_library(Devices STATIC ${Devices_SOURCES})

target_include_directories(Devices 
    PUBLIC ${CMAKE_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Devices
    PRIVATE Logger
    PRIVATE opencv_videoio
    PRIVATE opencv_core
    PRIVATE opencv_imgproc
    PRIVATE opencv_highgui
)
