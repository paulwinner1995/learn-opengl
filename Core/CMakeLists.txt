cmake_minimum_required(VERSION 3.10)

project(SGEngineCore)

add_library(core STATIC 
    includes/SGE/test.h 
    src/test.cpp
)
add_subdirectory(lib/glfw ${CMAKE_CURRENT_BINARY_DIR}/glfw)
add_subdirectory(lib/glad ${CMAKE_CURRENT_BINARY_DIR}/glad)

target_include_directories(core PUBLIC includes)

target_link_libraries(core PRIVATE glfw)
target_link_libraries(core PRIVATE glad)
