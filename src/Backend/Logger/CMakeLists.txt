set (Logger_SOURCES
    logger.cpp
)

add_library(Logger STATIC ${Logger_SOURCES})

target_include_directories(Logger 
    PUBLIC ${CMAKE_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}

)
