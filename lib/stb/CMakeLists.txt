set(STB_INCLUDE_DIR ${CMAKE_CURRENT_LIST_DIR}/include)
set(STB_SOURCE_DIR  ${CMAKE_CURRENT_LIST_DIR}/src)

add_library(stb ${STB_SOURCE_DIR}/stb_image.cpp)

target_include_directories(stb PUBLIC ${STB_INCLUDE_DIR})
