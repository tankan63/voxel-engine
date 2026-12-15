// Quest 6: add to src/Mesher.hpp
//
//   MeshData buildMesh(const World& world, const glm::ivec3& chunk);
//
// Like the Quest 5 mesher, but looks into neighbouring chunks at the borders.
// Positions are still local to the chunk (0..32). A missing chunk gives an empty
// mesh, and a missing neighbour counts as Air.

#include "Mesher.hpp"
#include "World.hpp"
#include "helpers.hpp"

#include <doctest/doctest.h>

TEST_CASE("a missing chunk makes an empty mesh")
{
    CHECK(buildMesh(World{}, {4, 5, 6}).indices.empty());
}

TEST_CASE("faces between touching chunks are hidden")
{
    const glm::ivec3 axes[] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    for (const glm::ivec3& axis : axes)
    {
        CAPTURE(axis.x);
        CAPTURE(axis.y);
        CAPTURE(axis.z);
        World world;
        world.set(axis * -1, Voxel::Rock); // last voxel of one chunk
        world.set(axis * 0, Voxel::Rock);  // first voxel of the next

        const MeshFacts before = inspect(buildMesh(world, axis * -1));
        const MeshFacts after = inspect(buildMesh(world, axis * 0));
        REQUIRE(before.indicesValid);
        REQUIRE(after.indicesValid);
        CHECK(before.area == doctest::Approx(5));
        CHECK(after.area == doctest::Approx(5));
    }
}

TEST_CASE("an air neighbour leaves the border face visible")
{
    World world;
    world.set({31, 0, 0}, Voxel::Rock);
    world.set({40, 0, 0}, Voxel::Rock); // the neighbour exists, but isn't touching
    CHECK(inspect(buildMesh(world, {0, 0, 0})).area == doctest::Approx(6));
}

TEST_CASE("positions are local to the chunk")
{
    World world;
    world.set({-1, 64, 33}, Voxel::Rock);
    const MeshFacts facts = inspect(buildMesh(world, {-1, 2, 1}));
    REQUIRE(facts.indicesValid);
    CHECK(facts.windingValid);
    CHECK(near(facts.min, {31, 0, 1}));
    CHECK(near(facts.max, {32, 1, 2}));
}
