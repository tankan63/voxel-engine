cmake_minimum_required(VERSION 3.15)
project(VoxelEngine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Lets clangd / editors understand the project
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

find_package(SDL2 REQUIRED CONFIG)
find_package(glm REQUIRED CONFIG)
find_package(OpenGL REQUIRED)

add_executable(voxel
    src/main.cpp
    src/glad.c
)

target_include_directories(voxel PRIVATE include)

target_compile_options(voxel PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>)

target_link_libraries(voxel PRIVATE
    SDL2::SDL2
    glm::glm
    OpenGL::GL
    ${CMAKE_DL_LIBS}
)
