#pragma once
// Shared helpers for the tests. Nothing here depends on your engine code.

#include <glm/glm.hpp>

#include <cmath>
#include <cstddef>

inline bool near(float a, float b, float eps = 1e-3f) { return std::abs(a - b) <= eps; }

inline bool near(const glm::vec3& a, const glm::vec3& b, float eps = 1e-3f)
{
    return near(a.x, b.x, eps) && near(a.y, b.y, eps) && near(a.z, b.z, eps);
}

// Facts about a mesh that hold however you split its faces into triangles, so
// they stay true if you add greedy meshing later.
struct MeshFacts
{
    bool indicesValid = true;   // whole triangles, and no index past the end
    bool windingValid = true;   // triangles are counter-clockwise seen from outside
    double area = 0.0;          // total surface area = number of exposed voxel faces
    double volume = 0.0;        // volume enclosed by the mesh = number of solid voxels
    glm::vec3 min{1e9f};
    glm::vec3 max{-1e9f};
};

template <typename Mesh>
MeshFacts inspect(const Mesh& mesh)
{
    MeshFacts facts;
    if (mesh.indices.size() % 3 != 0)
    {
        facts.indicesValid = false;
        return facts;
    }
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3)
    {
        for (std::size_t k = 0; k < 3; ++k)
            if (mesh.indices[i + k] >= mesh.vertices.size())
            {
                facts.indicesValid = false;
                return facts;
            }

        const auto& a = mesh.vertices[mesh.indices[i]];
        const auto& b = mesh.vertices[mesh.indices[i + 1]];
        const auto& c = mesh.vertices[mesh.indices[i + 2]];
        const glm::vec3 cross = glm::cross(b.position - a.position, c.position - a.position);

        facts.area += glm::length(cross) * 0.5;
        facts.volume += glm::dot(a.position, glm::cross(b.position, c.position)) / 6.0;
        for (const auto* v : {&a, &b, &c})
        {
            if (!(glm::dot(cross, v->normal) > 0.0f)) facts.windingValid = false;
            facts.min = glm::min(facts.min, v->position);
            facts.max = glm::max(facts.max, v->position);
        }
    }
    return facts;
}
