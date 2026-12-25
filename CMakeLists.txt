cmake_minimum_required(VERSION 3.16)
project(EYE LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(EXECUTABLE_NAME ${PROJECT_NAME})

find_package(OpenCV 4 REQUIRED CONFIG COMPONENTS
    core imgproc highgui imgcodecs videoio face tracking calib3d dnn objdetect
    HINTS "${CMAKE_SOURCE_DIR}/3rdparty/opencv/build/install/lib/cmake/opencv4")
if(APPLE)
    enable_language(OBJCXX)
endif()
add_subdirectory(src)

include(CTest)
if(BUILD_TESTING AND EXISTS "${PROJECT_SOURCE_DIR}/models/webface_r50_pfc.onnx"
   AND EXISTS "${PROJECT_SOURCE_DIR}/models/face_detection_yunet_2023mar.onnx")
    add_executable(model_test tests/models.cpp)
    target_link_libraries(model_test PRIVATE Face ${OpenCV_LIBS})
    add_test(NAME synthetic_models COMMAND model_test
             WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
endif()

if(APPLE)
    add_subdirectory(head-feeds)
endif()

if(BUILD_TESTING)
    add_executable(motion_test tests/motion.cpp)
    target_include_directories(motion_test PRIVATE include)
    add_test(NAME scroll_motion COMMAND motion_test)
endif()
