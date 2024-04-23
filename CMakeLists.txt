cmake_minimum_required(VERSION 3.10)

project(LearnOpenGL)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED true)

set(DEMO_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(DEMO_SOURCE_DIR  ${CMAKE_CURRENT_SOURCE_DIR}/src)

file(GLOB_RECURSE DEMO_SOURCES ${DEMO_SOURCE_DIR}/*.cpp)

add_subdirectory(lib)

add_executable(demo ${DEMO_SOURCES})

target_include_directories(demo PRIVATE ${DEMO_INCLUDE_DIR})

target_link_libraries(demo glad stb)
