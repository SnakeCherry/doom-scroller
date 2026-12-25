set (Utils_SOURCES
    Utils.cpp
)

add_library(Utils STATIC ${Utils_SOURCES})

target_include_directories(Utils PRIVATE
    PUBLIC ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(Utils 
    PUBLIC Logger

)
