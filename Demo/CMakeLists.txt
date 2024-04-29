cmake_minimum_required(VERSION 3.15)

project(SGEngineDemo)

add_executable(demo ${CMAKE_CURRENT_LIST_DIR}/src/main.cpp)

target_link_libraries(demo PRIVATE core)

set_target_properties(demo PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}/bin/)
