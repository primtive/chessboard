file(GLOB SOURCES src/*.*)
if(COMMAND idf_component_register)
    idf_component_register(SRCS ${SOURCES}
                    INCLUDE_DIRS "include")
    return()
endif()

add_library(boardgames INTERFACE)
target_include_directories(boardgames INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
