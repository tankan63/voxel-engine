// Quest 5: src/Mesher.hpp
//
//   struct Vertex   { glm::vec3 position; glm::vec3 normal; glm::vec3 color; };
//   struct MeshData { std::vector<Vertex> vertices; std::vector<std::uint32_t> indices; };
//
//   MeshData buildMesh(const Chunk& chunk);
//
// Voxel (x,y,z) fills the cube from (x,y,z) to (x+1,y+1,z+1). Emit a face only where
// the neighbour is Air. Triangles are counter-clockwise seen from outside.
// Anything beyond the chunk counts as Air.

#include "Chunk.hpp"
#include "Mesher.hpp"
#include "helpers.hpp"

#include <doctest/doctest.h>

#include <random>

TEST_CASE("an empty chunk makes an empty mesh")
{
    const MeshData mesh = buildMesh(Chunk{});
    CHECK(mesh.vertices.empty());
    CHECK(mesh.indices.empty());
}

TEST_CASE("one voxel makes one closed cube in the right place")
{
    Chunk chunk;
    chunk.set(3, 4, 5, Voxel::Rock);
    const MeshData mesh = buildMesh(chunk);
    const MeshFacts facts = inspect(mesh);

    REQUIRE(facts.indicesValid);
    CHECK(mesh.indices.size() == 36); // 6 faces x 2 triangles x 3 corners
    CHECK(facts.windingValid);
    CHECK(facts.area == doctest::Approx(6));
    CHECK(facts.volume == doctest::Approx(1));
    CHECK(near(facts.min, {3, 4, 5}));
    CHECK(near(facts.max, {4, 5, 6}));
}

TEST_CASE("normals are unit length and point along an axis")
{
    Chunk chunk;
    chunk.set(0, 0, 0, Voxel::Rock);
    for (const Vertex& v : buildMesh(chunk).vertices)
    {
        CHECK(near(glm::length(v.normal), 1.0f));
        CHECK(near(std::abs(v.normal.x) + std::abs(v.normal.y) + std::abs(v.normal.z), 1.0f));
    }
}

TEST_CASE("touching voxels hide their shared faces")
{
    const glm::ivec3 steps[] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    for (const glm::ivec3& step : steps)
    {
        CAPTURE(step.x);
        CAPTURE(step.y);
        CAPTURE(step.z);
        Chunk chunk;
        chunk.set(8, 8, 8, Voxel::Rock);
        chunk.set(8 + step.x, 8 + step.y, 8 + step.z, Voxel::Grass); // type doesn't matter
        const MeshFacts facts = inspect(buildMesh(chunk));
        REQUIRE(facts.indicesValid);
        CHECK(facts.area == doctest::Approx(10));
        CHECK(facts.volume == doctest::Approx(2));
    }
}

TEST_CASE("a full chunk is just its outer shell")
{
    const int n = Chunk::SIZE;
    Chunk chunk;
    for (int y = 0; y < n; ++y)
        for (int z = 0; z < n; ++z)
            for (int x = 0; x < n; ++x) chunk.set(x, y, z, Voxel::Rock);

    const MeshFacts facts = inspect(buildMesh(chunk));
    REQUIRE(facts.indicesValid);
    CHECK(facts.windingValid);
    CHECK(facts.area == doctest::Approx(6 * n * n));
    CHECK(facts.volume == doctest::Approx(n * n * n));
}

TEST_CASE("random chunks: every exposed face appears, and nothing else")
{
    for (unsigned seed = 1; seed <= 5; ++seed)
    {
        CAPTURE(seed);
        std::mt19937 rng(seed);
        Chunk chunk;
        for (int y = 0; y < Chunk::SIZE; ++y)
            for (int z = 0; z < Chunk::SIZE; ++z)
                for (int x = 0; x < Chunk::SIZE; ++x) chunk.set(x, y, z, static_cast<Voxel>(rng() % 4));

        int solid = 0, exposed = 0;
        const glm::ivec3 sides[] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
        for (int y = 0; y < Chunk::SIZE; ++y)
            for (int z = 0; z < Chunk::SIZE; ++z)
                for (int x = 0; x < Chunk::SIZE; ++x)
                {
                    if (chunk.get(x, y, z) == Voxel::Air) continue;
                    ++solid;
                    for (const auto& s : sides) exposed += chunk.get(x + s.x, y + s.y, z + s.z) == Voxel::Air;
                }

        const MeshFacts facts = inspect(buildMesh(chunk));
        REQUIRE(facts.indicesValid);
        CHECK(facts.windingValid);
        CHECK(facts.area == doctest::Approx(exposed));
        CHECK(facts.volume == doctest::Approx(solid));
    }
}

TEST_CASE("each voxel type has its own colour")
{
    const auto colorOf = [](Voxel type) {
        Chunk chunk;
        chunk.set(0, 0, 0, type);
        const MeshData mesh = buildMesh(chunk);
        REQUIRE_FALSE(mesh.vertices.empty());
        return mesh.vertices.front().color;
    };
    CHECK_FALSE(near(colorOf(Voxel::Grass), colorOf(Voxel::Rock)));
    CHECK_FALSE(near(colorOf(Voxel::Grass), colorOf(Voxel::Snow)));
    CHECK_FALSE(near(colorOf(Voxel::Rock), colorOf(Voxel::Snow)));
}
