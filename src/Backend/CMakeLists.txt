cmake_policy(SET CMP0079 NEW)

add_subdirectory(Logger) #No dependencies
add_subdirectory(Utils) # Depends on Logger
add_subdirectory(Devices) # Depends on Logger
add_subdirectory(Face) # Depends on Logger and Utils
add_subdirectory(Scroll) # Depends on Logger and Utils


set(Backend_SOURCES 
    Application.cpp  
)

add_library(Backend STATIC ${Backend_SOURCES})


target_include_directories(Backend
    PUBLIC ${CMAKE_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}

)


target_link_libraries(Backend PRIVATE
    Face # Will bring in Utils & Logger as a result
    Scroll # Will bring in Utils & Logger transitively

    opencv_core
    opencv_imgproc
    opencv_highgui
    opencv_imgcodecs
    opencv_videoio
    opencv_face
    opencv_tracking
    opencv_calib3d
)
