set (Face_SOURCES
    FaceEmbedding.cpp
    FaceRecognition.cpp
    FaceTrackerMOSSE.cpp
    FaceTracker.cpp
    Models/YuNet.cpp
    Models/ArcFace.cpp
)

#Create Face Library
add_library(Face STATIC ${Face_SOURCES})

target_include_directories(Face
    PUBLIC ${CMAKE_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Face
     PUBLIC Utils # Brings in Logger Transitively
     PUBLIC Devices #Brings in Logger Transitively
     PRIVATE opencv_core opencv_dnn opencv_objdetect opencv_calib3d
     PRIVATE opencv_face
     PRIVATE opencv_tracking

)
