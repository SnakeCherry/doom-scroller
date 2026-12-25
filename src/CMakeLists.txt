
cmake_policy(SET CMP0079 NEW)

add_subdirectory(Backend)


set(SOURCES 
    main.cpp
)

add_executable(${EXECUTABLE_NAME} ${SOURCES})

target_include_directories(${EXECUTABLE_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/include
)



target_link_libraries(${EXECUTABLE_NAME} PRIVATE Backend ${OpenCV_LIBS})

#Set Output Directory
set_target_properties(${EXECUTABLE_NAME} PROPERTIES
    #Place Executable in out/build
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

# --- Automated Signing for macOS ---
if(APPLE)
    add_custom_command(TARGET ${EXECUTABLE_NAME} POST_BUILD
        COMMAND codesign --force --deep --sign - 
                --entitlements ${CMAKE_SOURCE_DIR}/entitlements.plist 
                $<TARGET_FILE:${EXECUTABLE_NAME}>
        COMMENT "Ad-hoc signing ${EXECUTABLE_NAME} with entitlements for macOS"
    )
endif()
