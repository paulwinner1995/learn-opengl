set(GLAD_INCLUDE_DIR ${CMAKE_CURRENT_LIST_DIR}/include)
set(GLAD_SOURCE_DIR  ${CMAKE_CURRENT_LIST_DIR}/src)

add_library(glad ${GLAD_SOURCE_DIR}/glad.c)

target_include_directories(glad PUBLIC ${GLAD_INCLUDE_DIR} /usr/local/include)
