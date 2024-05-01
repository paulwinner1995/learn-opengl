cmake_minimum_required(VERSION 3.15)

project(SGEngineDemo)

file(GLOB_RECURSE HEADERS ${CMAKE_CURRENT_LIST_DIR}/src/*.h)
file(GLOB_RECURSE SOURCES ${CMAKE_CURRENT_LIST_DIR}/src/*.cpp)

add_executable(demo ${HEADERS} ${SOURCES})

target_link_libraries(demo PRIVATE core)
target_include_directories(demo PRIVATE ${CMAKE_CURRENT_LIST_DIR}/src)

set_target_properties(demo PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/bin/)
