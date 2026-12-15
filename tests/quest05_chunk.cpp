// Quest 5: src/Chunk.hpp
//
//   enum class Voxel : std::uint8_t { Air = 0, Grass, Rock, Snow };
//
//   class Chunk {                       // starts full of Air
//   public:
//       static constexpr int SIZE = 32;
//       Voxel get(int x, int y, int z) const;      // Air if out of range
//       void  set(int x, int y, int z, Voxel v);   // ignored if out of range
//   };

#include "Chunk.hpp"

#include <doctest/doctest.h>

namespace
{
Voxel pattern(int x, int y, int z) { return static_cast<Voxel>((x + y * 3 + z * 7 + x * y * z) % 4); }
} // namespace

TEST_CASE("a new chunk is all air")
{
    const Chunk chunk;
    int solid = 0;
    for (int y = 0; y < Chunk::SIZE; ++y)
        for (int z = 0; z < Chunk::SIZE; ++z)
            for (int x = 0; x < Chunk::SIZE; ++x) solid += chunk.get(x, y, z) != Voxel::Air;
    CHECK(solid == 0);
}

TEST_CASE("every voxel has its own storage")
{
    // Fails if two coordinates share an index, e.g. from a typo in x + z*32 + y*32*32
    Chunk chunk;
    for (int y = 0; y < Chunk::SIZE; ++y)
        for (int z = 0; z < Chunk::SIZE; ++z)
            for (int x = 0; x < Chunk::SIZE; ++x) chunk.set(x, y, z, pattern(x, y, z));

    int wrong = 0;
    for (int y = 0; y < Chunk::SIZE; ++y)
        for (int z = 0; z < Chunk::SIZE; ++z)
            for (int x = 0; x < Chunk::SIZE; ++x) wrong += chunk.get(x, y, z) != pattern(x, y, z);
    CHECK(wrong == 0);
}

TEST_CASE("outside the chunk is air, and writing there does nothing")
{
    Chunk chunk;
    for (int y = 0; y < Chunk::SIZE; ++y)
        for (int z = 0; z < Chunk::SIZE; ++z)
            for (int x = 0; x < Chunk::SIZE; ++x) chunk.set(x, y, z, Voxel::Rock);

    const int n = Chunk::SIZE;
    const int outside[][3] = {{-1, 0, 0}, {0, -1, 0}, {0, 0, -1}, {n, 0, 0}, {0, n, 0}, {0, 0, n}, {-1, 5, n}};
    for (const auto& p : outside)
    {
        CAPTURE(p[0]);
        CAPTURE(p[1]);
        CAPTURE(p[2]);
        chunk.set(p[0], p[1], p[2], Voxel::Air);
        CHECK(chunk.get(p[0], p[1], p[2]) == Voxel::Air);
    }

    int damaged = 0;
    for (int y = 0; y < n; ++y)
        for (int z = 0; z < n; ++z)
            for (int x = 0; x < n; ++x) damaged += chunk.get(x, y, z) != Voxel::Rock;
    CHECK(damaged == 0);
}
