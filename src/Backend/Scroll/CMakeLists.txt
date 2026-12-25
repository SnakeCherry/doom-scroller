set (Scroll_SOURCES 
    ScrollMain.cpp
)


if (WIN32)
    list(APPEND Scroll_SOURCES ScrollController/ScrollController_windows.cpp)
elseif (APPLE)
    list(APPEND Scroll_SOURCES ScrollController/ScrollController_macOS.mm)
    #set(CMAKE_OSX_DEPLOYMENT_TARGET "15.0" CACHE STRING "Minimum MacOS Version")
    #set(CMAKE_OSX_SYSROOT macosx15.5)
elseif(UNIX)
    list(APPEND Scroll_SOURCES ScrollController/ScrollController_linux_x11.cpp)
endif()

# Add Scroll library
add_library(Scroll STATIC ${Scroll_SOURCES})

target_include_directories(Scroll PRIVATE
    PUBLIC ${CMAKE_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Scroll 
    PUBLIC Utils # Brings in Logger transitively
    PRIVATE opencv_core
)


if (WIN32)
    target_link_libraries(Scroll PRIVATE user32)                               
elseif(APPLE)                                                                              
    find_library(COCOA_LIBRARY Cocoa)                                                      
    find_library(ACCELERATE_LIBRARY Accelerate)                                            
    find_library(AVFOUNDATION_LIBRARY AVFoundation)                                        
    find_library(COREVIDEO_LIBRARY CoreVideo)                                              
    find_library(COREMEDIA_LIBRARY CoreMedia)                                              
    target_link_libraries(Scroll PRIVATE                                       
         ${COCOA_LIBRARY}                                                                  
         ${ACCELERATE_LIBRARY}                                                             
         ${AVFOUNDATION_LIBRARY}                                                           
         ${COREVIDEO_LIBRARY}                                                              
         ${COREMEDIA_LIBRARY}                                                              
    )                                                                                      
                                                                                           
    find_library(APP_SERVICES ApplicationServices)                                         
    if(APP_SERVICES)                                                                       
        target_link_libraries(Scroll PRIVATE ${APP_SERVICES})                  
    else()                                                                                 
        target_link_libraries(Scroll PRIVATE "-framework ApplicationServices") 
    endif()                                                                                
elseif(UNIX)                                                                               
    find_package(X11 REQUIRED)                                                             
    target_include_directories(Scroll PRIVATE ${X11_INCLUDE_DIR})              
    target_link_libraries(Scroll PRIVATE ${X11_LIBRARIES} Xtst)                
endif()                                                                                    

