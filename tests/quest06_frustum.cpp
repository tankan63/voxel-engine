// Quest 6: src/Frustum.hpp
//
//   class Frustum {
//   public:
//       explicit Frustum(const glm::mat4& projectionTimesView);
//       bool intersects(const glm::vec3& boxMin, const glm::vec3& boxMax) const;
//   };
//
// Saying "visible" for a box just outside a corner is fine. Saying "hidden" for one
// that can be seen is a bug: chunks would vanish at the edge of the screen.

#include "Frustum.hpp"

#include <doctest/doctest.h>
#include <glm/gtc/matrix_transform.hpp>

#include <random>

namespace
{
const glm::mat4 PROJECTION = glm::perspective(glm::radians(70.0f), 16.0f / 9.0f, 0.5f, 500.0f);

bool visible(const Frustum& frustum, const glm::vec3& center, float half = 1.0f)
{
    return frustum.intersects(center - glm::vec3(half), center + glm::vec3(half));
}
} // namespace

TEST_CASE("looking down -Z from the origin")
{
    const Frustum frustum(PROJECTION);
    CHECK(visible(frustum, {0, 0, -50}));
    CHECK_FALSE(visible(frustum, {0, 0, 50}));      // behind
    CHECK_FALSE(visible(frustum, {-200, 0, -50}));  // left
    CHECK_FALSE(visible(frustum, {200, 0, -50}));   // right
    CHECK_FALSE(visible(frustum, {0, 200, -50}));   // above
    CHECK_FALSE(visible(frustum, {0, -200, -50}));  // below
    CHECK_FALSE(visible(frustum, {0, 0, -600}));    // past the far plane
}

TEST_CASE("big boxes are visible even when their corners are not")
{
    const Frustum frustum(PROJECTION);
    CHECK(visible(frustum, {0, 0, 0}, 1000.0f));    // camera is inside the box
    CHECK(visible(frustum, {0, 0, -300}, 250.0f));
}

TEST_CASE("follows the camera")
{
    const glm::vec3 eye(100, 50, -30);
    const Frustum frustum(PROJECTION * glm::lookAt(eye, eye + glm::vec3(1, 0, 0), glm::vec3(0, 1, 0)));
    CHECK(visible(frustum, eye + glm::vec3(50, 0, 0)));
    CHECK_FALSE(visible(frustum, eye - glm::vec3(50, 0, 0)));
    CHECK_FALSE(visible(frustum, eye + glm::vec3(0, 0, -50)));
}

TEST_CASE("never hides a box whose centre is on screen")
{
    const glm::mat4 matrix = PROJECTION * glm::lookAt(glm::vec3(5, 9, 2), glm::vec3(-20, 3, 40), glm::vec3(0, 1, 0));
    const Frustum frustum(matrix);
    std::mt19937 rng(7);
    std::uniform_real_distribution<float> random(-400.0f, 400.0f);

    int onScreen = 0, wronglyHidden = 0;
    for (int i = 0; i < 20000; ++i)
    {
        const glm::vec3 p(random(rng), random(rng), random(rng));
        const glm::vec4 clip = matrix * glm::vec4(p, 1.0f);
        if (clip.w <= 0 || glm::abs(clip.x) > clip.w || glm::abs(clip.y) > clip.w || glm::abs(clip.z) > clip.w) continue;
        ++onScreen;
        wronglyHidden += !visible(frustum, p);
    }
    REQUIRE(onScreen > 100);
    CHECK(wronglyHidden == 0);
}
