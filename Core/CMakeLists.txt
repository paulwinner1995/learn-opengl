cmake_minimum_required(VERSION 3.10)

project(SGEngineCore)

set(SGE_CORE_INCLUDES 
    includes/SGE/Action/CloseWindow.h
    includes/SGE/Action/Command.h
    includes/SGE/File/Utils.h
    includes/SGE/Geometry/BufferGeometry.h
    includes/SGE/Input/Button.h
    includes/SGE/Math/Vector.h
    includes/SGE/Primitives/TexCoords.h
    includes/SGE/Primitives/Vertex.h
    includes/SGE/Render/Renderer.h
    includes/SGE/Render/Shader.h
    includes/SGE/Render/ShaderProgram.h
    includes/SGE/Texture/Texture.h
    includes/SGE/Application.h
)

set(SGE_CORE_SOURCES 
    src/Action/CloseWindow.cpp
    src/File/Utils.cpp
    src/Geometry/BufferGeometry.cpp
    src/Input/Button.cpp
    src/Math/Vector.cpp
    src/Primitives/Vertex.cpp
    src/Render/Renderer.cpp
    src/Render/Shader.cpp
    src/Render/ShaderProgram.cpp
    src/Texture/Texture.cpp
    src/Application.cpp
)

add_library(core STATIC ${SGE_CORE_INCLUDES} ${SGE_CORE_SOURCES})

add_subdirectory(lib/glfw ${CMAKE_CURRENT_BINARY_DIR}/glfw)
add_subdirectory(lib/glad ${CMAKE_CURRENT_BINARY_DIR}/glad)
add_subdirectory(lib/stb  ${CMAKE_CURRENT_BINARY_DIR}/stb)

target_include_directories(core 
    PUBLIC ${CMAKE_CURRENT_LIST_DIR}/includes
)

target_link_libraries(core PRIVATE glfw)
target_link_libraries(core PRIVATE glad)
target_link_libraries(core PRIVATE stb)
