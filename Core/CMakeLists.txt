cmake_minimum_required(VERSION 3.15)

project(SGEngineCore)

set(PRIVATE_INCLUDE_DIR ${CMAKE_CURRENT_LIST_DIR}/include/private)
set(PUBLIC_INCLUDE_DIR ${CMAKE_CURRENT_LIST_DIR}/include/public)
set(SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/src)

file(GLOB_RECURSE PRIVATE_HEADERS ${PRIVATE_INCLUDE_DIR}/*.h)
file(GLOB_RECURSE PUBLIC_HEADERS ${PUBLIC_INCLUDE_DIR}/*.h)
file(GLOB_RECURSE SOURCES ${SOURCE_DIR}/*.cpp)

add_subdirectory(lib/glfw ${CMAKE_CURRENT_BINARY_DIR}/glfw)
add_subdirectory(lib/glad ${CMAKE_CURRENT_BINARY_DIR}/glad)
add_subdirectory(lib/stb  ${CMAKE_CURRENT_BINARY_DIR}/stb)

add_library(core STATIC)

target_sources(core 
    PRIVATE ${PRIVATE_HEADERS} ${SOURCES}
    PUBLIC  ${PUBLIC_HEADERS}
)
target_include_directories(core 
    PRIVATE ${PRIVATE_INCLUDE_DIR}
    PUBLIC  ${PUBLIC_INCLUDE_DIR}
)

target_link_libraries(core PRIVATE glfw)
target_link_libraries(core PRIVATE glad)
target_link_libraries(core PRIVATE stb)
