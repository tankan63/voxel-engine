// Quest 7: src/Terrain.hpp
//
//   struct TerrainSettings {            // give every field a sensible default
//       int   seed;
//       float frequency;
//       int   octaves;
//       float amplitude;                // 0 means perfectly flat
//   };
//
//   class Terrain {
//   public:
//       explicit Terrain(const TerrainSettings& settings);
//       float heightAt(int worldX, int worldZ) const;
//       Chunk generate(const glm::ivec3& chunk) const;
//   };
//
// A voxel is solid exactly when its world y is below heightAt(x, z).

#include "Terrain.hpp"

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

namespace
{
TerrainSettings hills(int seed = 1337)
{
    TerrainSettings settings;
    settings.seed = seed;
    settings.frequency = 0.01f;
    settings.octaves = 4;
    settings.amplitude = 20.0f;
    return settings;
}
} // namespace

TEST_CASE("the same seed always gives the same world")
{
    const Terrain a(hills()), b(hills());
    (void)b.heightAt(999, 999); // asking in a different order must not matter
    int different = 0;
    for (int i = -100; i < 100; ++i) different += a.heightAt(i * 3, i * 5) != b.heightAt(i * 3, i * 5);
    CHECK(different == 0);
}

TEST_CASE("different seeds give different worlds")
{
    const Terrain a(hills(1)), b(hills(2));
    int different = 0;
    for (int i = -100; i < 100; ++i) different += a.heightAt(i * 3, i * 5) != b.heightAt(i * 3, i * 5);
    CHECK(different > 100);
}

TEST_CASE("the land has hills, and zero amplitude flattens them")
{
    const auto range = [](const Terrain& terrain) {
        float low = 1e9f, high = -1e9f;
        for (int x = -200; x < 200; x += 5)
            for (int z = -200; z < 200; z += 5)
            {
                low = std::min(low, terrain.heightAt(x, z));
                high = std::max(high, terrain.heightAt(x, z));
            }
        return high - low;
    };
    CHECK(range(Terrain(hills())) > 2.0f);

    TerrainSettings flat = hills();
    flat.amplitude = 0.0f;
    CHECK(range(Terrain(flat)) == doctest::Approx(0.0f));
}

TEST_CASE("no cliffs at chunk borders")
{
    // Fails if noise is sampled with local coordinates instead of world ones
    const Terrain terrain(hills());
    float steepest = 0.0f;
    for (int border = -96; border <= 96; border += 32)
        for (int i = -100; i < 100; ++i)
        {
            steepest = std::max(steepest, std::abs(terrain.heightAt(border, i) - terrain.heightAt(border - 1, i)));
            steepest = std::max(steepest, std::abs(terrain.heightAt(i, border) - terrain.heightAt(i, border - 1)));
        }
    CHECK(steepest < 5.0f);
}

TEST_CASE("generated chunks match heightAt, including at negative coordinates")
{
    const Terrain terrain(hills());
    int wrong = 0, solid = 0;
    for (int cx = -2; cx <= 1; ++cx)
        for (int cy = -2; cy <= 1; ++cy)
            for (int cz = -2; cz <= 1; ++cz)
            {
                const Chunk chunk = terrain.generate({cx, cy, cz});
                for (int y = 0; y < Chunk::SIZE; ++y)
                    for (int z = 0; z < Chunk::SIZE; ++z)
                        for (int x = 0; x < Chunk::SIZE; ++x)
                        {
                            const float height = terrain.heightAt(cx * 32 + x, cz * 32 + z);
                            const bool shouldBeSolid = static_cast<float>(cy * 32 + y) < height;
                            const bool isSolid = chunk.get(x, y, z) != Voxel::Air;
                            wrong += isSolid != shouldBeSolid;
                            solid += isSolid;
                        }
            }
    CHECK(wrong == 0);
    CHECK(solid > 0);
}
