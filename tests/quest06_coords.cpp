// Quest 6: src/Coords.hpp
//
//   glm::ivec3 worldToChunk(const glm::ivec3& world);   // which chunk is this voxel in?
//   glm::ivec3 worldToLocal(const glm::ivec3& world);   // where in it? always 0..31
//   glm::ivec3 localToWorld(const glm::ivec3& chunk, const glm::ivec3& local);
//
// Define these in a .cpp file, or mark them inline.

#include "Coords.hpp"

#include <doctest/doctest.h>

namespace
{
// Checks all three axes, so a fix applied to only x gets caught
void checkSplit(int world, int chunk, int local)
{
    CAPTURE(world);
    CHECK((worldToChunk({world, 0, 0}) == glm::ivec3(chunk, 0, 0)));
    CHECK((worldToChunk({0, world, 0}) == glm::ivec3(0, chunk, 0)));
    CHECK((worldToChunk({0, 0, world}) == glm::ivec3(0, 0, chunk)));
    CHECK((worldToLocal({world, 0, 0}) == glm::ivec3(local, 0, 0)));
    CHECK((worldToLocal({0, world, 0}) == glm::ivec3(0, local, 0)));
    CHECK((worldToLocal({0, 0, world}) == glm::ivec3(0, 0, local)));
}
} // namespace

TEST_CASE("positive coordinates")
{
    checkSplit(0, 0, 0);
    checkSplit(31, 0, 31);
    checkSplit(32, 1, 0);
    checkSplit(100, 3, 4);
}

TEST_CASE("negative coordinates round down, not towards zero")
{
    checkSplit(-1, -1, 31);
    checkSplit(-32, -1, 0);
    checkSplit(-33, -2, 31);
    checkSplit(-64, -2, 0);
}

TEST_CASE("splitting and rejoining gives back the same position")
{
    int wrong = 0;
    for (int i = -200; i <= 200; ++i)
    {
        const glm::ivec3 world(i, -i * 3, i * 7 + 1);
        wrong += localToWorld(worldToChunk(world), worldToLocal(world)) != world;
    }
    CHECK(wrong == 0);
}
