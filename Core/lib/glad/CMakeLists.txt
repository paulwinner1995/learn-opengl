cmake_minimum_required(VERSION 3.15)

project(glad)

add_library(glad STATIC)

target_include_directories(glad PUBLIC include)
target_sources(glad 
    PRIVATE src/glad.c
    PUBLIC  include/glad/glad.h
)
