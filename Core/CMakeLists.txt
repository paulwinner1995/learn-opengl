cmake_minimum_required(VERSION 3.10)

project(SGEngineCore)

add_library(${PROJECT_NAME} STATIC)

add_subdirectory(lib/glfw ${CMAKE_CURRENT_BINARY_DIR}/glfw)

target_include_directories(${PROJECT_NAME} PUBLIC ./includes)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)
