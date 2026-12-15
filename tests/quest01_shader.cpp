// Quest 1: src/Shader.hpp
//
//   class Shader {
//   public:
//       Shader(const std::string& vertexPath, const std::string& fragmentPath);
//       ~Shader();                  // deletes the program
//       bool   isValid() const;     // is there a working program?
//       bool   reload();            // re-read both files. On failure, return false
//                                   // and keep the old program running
//       GLuint id() const;          // program handle, 0 if there has never been one
//       void   use() const;
//       void   setFloat(const std::string& name, float value) const;
//       void   setVec3 (const std::string& name, const glm::vec3& value) const;
//       void   setMat4 (const std::string& name, const glm::mat4& value) const;
//   };
//
// A bad shader should print its error and leave isValid() false. It must not throw
// or exit. These tests open a hidden window to get a real OpenGL context.

#include <SDL2/SDL.h>
#include <glad/glad.h>

#include "Shader.hpp"
#include "helpers.hpp"

#include <doctest/doctest.h>
#include <glm/gtc/type_ptr.hpp>

#include <filesystem>
#include <fstream>
#include <string>
#include <type_traits>

namespace fs = std::filesystem;

namespace
{
const char* const VERTEX = R"(#version 410 core
layout(location = 0) in vec3 position;
uniform mat4 transform;
void main() { gl_Position = transform * vec4(position, 1.0); }
)";

const char* const FRAGMENT = R"(#version 410 core
out vec4 color;
uniform vec3 tint;
uniform float brightness;
void main() { color = vec4(tint * brightness, 1.0); }
)";

const char* const FRAGMENT_V2 = R"(#version 410 core
out vec4 color;
uniform float onlyInVersionTwo;
void main() { color = vec4(onlyInVersionTwo); }
)";

const char* const BROKEN = "#version 410 core\nvoid main() { this is not glsl }\n";

// Compiles on its own, but can't link with VERTEX, which never outputs "missing"
const char* const UNLINKABLE = R"(#version 410 core
in vec3 missing;
out vec4 color;
void main() { color = vec4(missing, 1.0); }
)";

struct GlFixture
{
    SDL_Window* window = nullptr;
    SDL_GLContext context = nullptr;
    fs::path dir;
    std::string vert, frag;

    GlFixture()
    {
        REQUIRE_MESSAGE(SDL_Init(SDL_INIT_VIDEO) == 0, SDL_GetError());
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        window = SDL_CreateWindow("tests", 0, 0, 64, 64, SDL_WINDOW_OPENGL | SDL_WINDOW_HIDDEN);
        REQUIRE_MESSAGE(window != nullptr, SDL_GetError());
        context = SDL_GL_CreateContext(window);
        REQUIRE_MESSAGE(context != nullptr, SDL_GetError());
        REQUIRE(gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress));

        dir = fs::temp_directory_path() / ("voxel-shader-test-" + std::to_string(SDL_GetPerformanceCounter()));
        fs::create_directories(dir);
        vert = (dir / "test.vert").string();
        frag = (dir / "test.frag").string();
        write(vert, VERTEX);
        write(frag, FRAGMENT);
    }

    ~GlFixture()
    {
        std::error_code ignored;
        if (!dir.empty()) fs::remove_all(dir, ignored);
        if (context) SDL_GL_DeleteContext(context);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }

    static void write(const std::string& path, const char* text) { std::ofstream(path) << text; }
};
} // namespace

TEST_CASE("a Shader cannot be copied")
{
    // Two copies would both delete the same GL program. Delete the copy constructor.
    CHECK_FALSE(std::is_copy_constructible<Shader>::value);
    CHECK_FALSE(std::is_copy_assignable<Shader>::value);
}

TEST_CASE_FIXTURE(GlFixture, "good shaders compile and link")
{
    Shader shader(vert, frag);
    REQUIRE(shader.isValid());
    CHECK(glIsProgram(shader.id()));

    shader.use();
    GLint current = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &current);
    CHECK(static_cast<GLuint>(current) == shader.id());
}

TEST_CASE_FIXTURE(GlFixture, "bad shaders are reported, not fatal")
{
    SUBCASE("missing file")
    {
        Shader shader((dir / "nope.vert").string(), frag);
        CHECK_FALSE(shader.isValid());
    }
    SUBCASE("compile error")
    {
        write(frag, BROKEN);
        Shader shader(vert, frag);
        CHECK_FALSE(shader.isValid());
    }
    SUBCASE("link error")
    {
        write(frag, UNLINKABLE);
        Shader shader(vert, frag);
        CHECK_FALSE(shader.isValid());
    }
}

TEST_CASE_FIXTURE(GlFixture, "uniforms reach the program")
{
    Shader shader(vert, frag);
    REQUIRE(shader.isValid());
    shader.use();

    glm::mat4 matrix(1.0f);
    matrix[3] = glm::vec4(5.0f, 6.0f, 7.0f, 1.0f);
    shader.setFloat("brightness", 0.25f);
    shader.setVec3("tint", {0.1f, 0.2f, 0.3f});
    shader.setMat4("transform", matrix);

    float brightness = 0.0f;
    glm::vec3 tint(0.0f);
    glm::mat4 transform(0.0f);
    glGetUniformfv(shader.id(), glGetUniformLocation(shader.id(), "brightness"), &brightness);
    glGetUniformfv(shader.id(), glGetUniformLocation(shader.id(), "tint"), glm::value_ptr(tint));
    glGetUniformfv(shader.id(), glGetUniformLocation(shader.id(), "transform"), glm::value_ptr(transform));

    CHECK(near(brightness, 0.25f));
    CHECK(near(tint, {0.1f, 0.2f, 0.3f}));
    // If this fails but the others pass, check the transpose argument
    CHECK(near(glm::vec3(transform[3]), {5.0f, 6.0f, 7.0f}));

    shader.setFloat("doesNotExist", 1.0f); // harmless
    CHECK(glGetError() == GL_NO_ERROR);
}

TEST_CASE_FIXTURE(GlFixture, "reload picks up edits")
{
    Shader shader(vert, frag);
    REQUIRE(shader.isValid());
    const GLuint before = shader.id();

    write(frag, FRAGMENT_V2);
    CHECK(shader.reload());
    REQUIRE(shader.isValid());
    CHECK(glGetUniformLocation(shader.id(), "onlyInVersionTwo") != -1);

    if (shader.id() != before)
        CHECK_MESSAGE(!glIsProgram(before), "the old program leaked: call glDeleteProgram on it");
}

TEST_CASE_FIXTURE(GlFixture, "a failed reload keeps the old program running")
{
    Shader shader(vert, frag);
    REQUIRE(shader.isValid());
    const GLuint before = shader.id();

    write(frag, BROKEN);
    CHECK_FALSE(shader.reload());
    CHECK(shader.isValid());
    CHECK(shader.id() == before);
    CHECK(glIsProgram(before));

    write(frag, FRAGMENT);
    CHECK(shader.reload());
    CHECK(shader.isValid());
}

TEST_CASE_FIXTURE(GlFixture, "a shader that started broken can be fixed with reload")
{
    write(frag, BROKEN);
    Shader shader(vert, frag);
    REQUIRE_FALSE(shader.isValid());

    write(frag, FRAGMENT);
    CHECK(shader.reload());
    CHECK(shader.isValid());
}

TEST_CASE_FIXTURE(GlFixture, "the destructor deletes the program")
{
    GLuint id = 0;
    {
        Shader shader(vert, frag);
        REQUIRE(shader.isValid());
        id = shader.id();
    }
    CHECK_FALSE(glIsProgram(id));
}
