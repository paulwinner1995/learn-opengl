cmake_minimum_required(VERSION 3.10)

project(stb)

add_library(stb STATIC 
    includes/stb/stb_image.h
    src/stb_image.cpp
)

target_include_directories(stb PUBLIC includes)
