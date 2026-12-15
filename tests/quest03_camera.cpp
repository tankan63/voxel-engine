// Quest 3: src/Camera.hpp
//
//   class Camera {
//   public:
//       glm::vec3 position;                 // starts at the origin, looking down -Z
//       glm::vec3 forward() const;          // unit length
//       glm::vec3 right() const;            // unit length, always horizontal
//       glm::mat4 viewMatrix() const;
//       void look(float yawDegrees, float pitchDegrees);
//                                           // turn by this much: +yaw right, +pitch up
//       void move(const glm::vec3& direction, float distance);
//                                           // direction.x = right, .y = world up,
//                                           // .z = forward. Any length, or zero.
//   };
//
// SDL's mouse y grows downwards, so pass -event.motion.yrel as the pitch.

#include "Camera.hpp"
#include "helpers.hpp"

#include <doctest/doctest.h>

TEST_CASE("a new camera sits at the origin looking down -Z")
{
    Camera camera;
    CHECK(near(camera.position, {0, 0, 0}));
    CHECK(near(camera.forward(), {0, 0, -1}));
    CHECK(near(camera.right(), {1, 0, 0}));
}

TEST_CASE("looking around")
{
    Camera camera;
    SUBCASE("positive yaw turns right")
    {
        camera.look(90, 0);
        CHECK(near(camera.forward(), {1, 0, 0}));
        CHECK(near(camera.right(), {0, 0, 1}));
    }
    SUBCASE("positive pitch looks up")
    {
        camera.look(0, 45);
        CHECK(near(camera.forward(), glm::normalize(glm::vec3(0, 1, -1))));
    }
    SUBCASE("turns add up")
    {
        for (int i = 0; i < 4; ++i) camera.look(90, 0);
        CHECK(near(camera.forward(), {0, 0, -1}));
    }
}

TEST_CASE("pitch is clamped so the view never flips")
{
    for (float pitch : {1000.0f, -1000.0f})
    {
        CAPTURE(pitch);
        Camera camera;
        camera.look(0, pitch);

        CHECK(camera.forward().y * pitch > 0.0f);       // still looking the right way
        CHECK(std::abs(camera.forward().y) > 0.98f);    // nearly vertical
        CHECK(camera.forward().z < 0.0f);               // but not past it
        CHECK(near(camera.right(), {1, 0, 0}));

        const glm::mat4 view = camera.viewMatrix();
        for (int c = 0; c < 4; ++c)
            for (int r = 0; r < 4; ++r) CHECK(std::isfinite(view[c][r]));

        // The clamp must limit the stored pitch, not just the result. Otherwise
        // the mouse feels stuck until you undo all the extra movement.
        camera.look(0, pitch > 0 ? -45.0f : 45.0f);
        CHECK(std::abs(camera.forward().y) < 0.8f);
    }
}

TEST_CASE("moving")
{
    Camera camera;
    SUBCASE("forward, right and up")
    {
        camera.move({0, 0, 1}, 2);
        CHECK(near(camera.position, {0, 0, -2}));
        camera.move({1, 0, 0}, 3);
        CHECK(near(camera.position, {3, 0, -2}));
        camera.move({0, 1, 0}, 4);
        CHECK(near(camera.position, {3, 4, -2}));
    }
    SUBCASE("follows where you look")
    {
        camera.look(90, 0);
        camera.move({0, 0, 1}, 5);
        CHECK(near(camera.position, {5, 0, 0}));
    }
    SUBCASE("diagonals are not faster")
    {
        camera.move({1, 0, 1}, 10);
        CHECK(near(glm::length(camera.position), 10.0f));
    }
    SUBCASE("no keys held means no movement, and no NaN")
    {
        camera.move({0, 0, 0}, 10);
        CHECK(near(camera.position, {0, 0, 0}));
    }
}

TEST_CASE("the view matrix puts the camera at the centre")
{
    Camera camera;
    camera.position = {10, 20, 30};
    camera.look(37, -21);
    const glm::mat4 view = camera.viewMatrix();

    const auto toView = [&](const glm::vec3& p) { return glm::vec3(view * glm::vec4(p, 1)); };
    CHECK(near(toView(camera.position), {0, 0, 0}));
    CHECK(near(toView(camera.position + camera.forward() * 5.0f), {0, 0, -5}));
    CHECK(near(toView(camera.position + camera.right() * 5.0f), {5, 0, 0}));
}
