// Quest 6: src/World.hpp
//
//   class World {
//   public:
//       Voxel get(const glm::ivec3& world) const;      // Air where no chunk exists
//       void  set(const glm::ivec3& world, Voxel v);   // creates the chunk if needed
//       const Chunk* findChunk(const glm::ivec3& chunk) const;  // nullptr if missing
//   };

#include "World.hpp"

#include <doctest/doctest.h>

TEST_CASE("an empty world is air with no chunks")
{
    const World world;
    CHECK(world.get({0, 0, 0}) == Voxel::Air);
    CHECK(world.get({-500, 20, 9000}) == Voxel::Air);
    CHECK(world.findChunk({0, 0, 0}) == nullptr);
}

TEST_CASE("setting a voxel creates only the chunk it belongs to")
{
    World world;
    world.set({-1, 40, 5}, Voxel::Rock);

    CHECK(world.get({-1, 40, 5}) == Voxel::Rock);
    CHECK(world.get({0, 40, 5}) == Voxel::Air);

    const Chunk* chunk = world.findChunk({-1, 1, 0});
    REQUIRE(chunk != nullptr);
    CHECK(chunk->get(31, 8, 5) == Voxel::Rock);
    CHECK(world.findChunk({0, 0, 0}) == nullptr);
    CHECK(world.findChunk({0, 1, 0}) == nullptr);
}

TEST_CASE("reading does not create chunks")
{
    World world;
    (void)world.get({100, 100, 100});
    CHECK(world.findChunk({3, 3, 3}) == nullptr);
}

TEST_CASE("chunks with similar coordinates stay separate")
{
    // Catches a chunk map whose equality test or key packing mixes axes or signs
    World world;
    const auto typeAt = [](int x, int y, int z) { return static_cast<Voxel>(1 + (x + 2 + (y + 2) * 2 + (z + 2) * 4) % 3); };
    for (int x = -2; x <= 2; ++x)
        for (int y = -2; y <= 2; ++y)
            for (int z = -2; z <= 2; ++z) world.set({x * 32, y * 32, z * 32}, typeAt(x, y, z));

    int wrong = 0;
    for (int x = -2; x <= 2; ++x)
        for (int y = -2; y <= 2; ++y)
            for (int z = -2; z <= 2; ++z) wrong += world.get({x * 32, y * 32, z * 32}) != typeAt(x, y, z);
    CHECK(wrong == 0);
}
