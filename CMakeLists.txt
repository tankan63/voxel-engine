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

option(VOXEL_SANITIZE "Build with address and undefined-behaviour sanitizers" OFF)
if(VOXEL_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

# Everything except main.cpp goes in a library, so the tests can use it too.
# New .cpp files in src/ are picked up automatically.
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(REMOVE_ITEM ENGINE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

add_library(engine STATIC src/glad.c ${ENGINE_SOURCES})
target_include_directories(engine PUBLIC include src)
target_compile_options(engine PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra>)
target_link_libraries(engine PUBLIC
    SDL2::SDL2
    glm::glm
    OpenGL::GL
    ${CMAKE_DL_LIBS}
)

add_executable(voxel src/main.cpp)
target_compile_options(voxel PRIVATE -Wall -Wextra)
target_link_libraries(voxel PRIVATE engine)

# Tests are opt-in: ./scripts/test.sh turns them on
option(VOXEL_TESTS "Build the unit tests" OFF)
if(VOXEL_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
