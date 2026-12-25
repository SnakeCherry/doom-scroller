add_executable(EYE-feed feed.mm)
set_target_properties(EYE-feed PROPERTIES
    OBJCXX_STANDARD 17 OBJCXX_STANDARD_REQUIRED YES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
target_compile_options(EYE-feed PRIVATE -fobjc-arc)
target_link_libraries(EYE-feed PRIVATE Face opencv_objdetect opencv_videoio
    opencv_imgproc "-framework Cocoa" "-framework ApplicationServices")

if(BUILD_TESTING AND EXISTS "${PROJECT_SOURCE_DIR}/models/face_detection_yunet_2023mar.onnx")
    add_test(NAME head_feeds COMMAND EYE-feed --test
             WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}")
endif()
