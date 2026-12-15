find_package(doctest REQUIRED CONFIG)

# quest_test(<name> <header>...)
# Builds tests/<name>.cpp once every listed header exists in src/. Until then the
# test is "locked", so quests you haven't reached yet don't break the build.
# Each test is its own program, so one that doesn't compile can't block the rest.
function(quest_test name)
    foreach(header ${ARGN})
        if(NOT EXISTS ${PROJECT_SOURCE_DIR}/src/${header})
            message(STATUS "[locked] ${name}: needs src/${header}")
            return()
        endif()
    endforeach()
    add_executable(${name} ${name}.cpp main.cpp)
    target_link_libraries(${name} PRIVATE engine doctest::doctest)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES TIMEOUT 60)
endfunction()

quest_test(quest01_shader   Shader.hpp)
quest_test(quest03_camera   Camera.hpp)
quest_test(quest05_chunk    Chunk.hpp)
quest_test(quest05_mesher   Chunk.hpp Mesher.hpp)
quest_test(quest06_coords   Coords.hpp)
quest_test(quest06_world    World.hpp)
quest_test(quest06_borders  World.hpp Mesher.hpp)
quest_test(quest06_frustum  Frustum.hpp)
quest_test(quest07_terrain  Terrain.hpp)
