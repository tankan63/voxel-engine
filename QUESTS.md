# Quest Log: Voxel Terrain Engine

**Main quest:** a lightweight engine for building large, moody, explorable landscapes, in the spirit of the maps in *Death Stranding 2*: long sightlines, mountains, rivers, fog and weather.

**How to use this**
- Go in order. Each quest ends with something you can see on screen.
- Tick the boxes as you go, and commit at the end of every quest.
- *Done when* is the test. If it passes, move on, even if the code is ugly.
- Stuck? Open the hints first, then ask for help.
- Side quests are optional. Nothing later depends on them.

**Working test-first**
1. Open the quest's test file in `tests/`. The comment at the top lists the classes and functions to write.
2. Create the header it names in `src/`. That unlocks the test, which fails at first. That's the point.
3. Run `./scripts/test.sh --watch 5` (for Quest 5) and write code until it passes.
4. Tidy up while the tests keep you safe, then look at it on screen.

`./scripts/test.sh` runs every unlocked test. Found a bug the tests missed? Write a test that fails because of it, *then* fix it. If you want a different design from the one in a test's comment, change the test: it's your engine.

**The route:** blocky voxels first, because they are simple and teach chunks, meshing and culling. Then smooth terrain in Act III, which reuses nearly everything. Then the look.

| Act | Quests | You end up with |
|---|---|---|
| I. Relearn the craft | 1–4 | A lit cube you can fly around |
| II. A blocky world | 5–9 | Endless hills streaming in around you |
| III. Real terrain | 10–13 | Smooth mountains out to the horizon |
| IV. Atmosphere | 14–17 | The mood |
| V. World builder | 18–19 | A tool for making maps |

---

## Act I: Relearn the craft

### Quest 0: Set up camp
- [x] Toolchain installed, project builds, window opens
- [x] `./scripts/dev.sh` rebuilds and relaunches on save

### Quest 1: First triangle
*Relearn: the graphics pipeline, VAOs, VBOs, shaders.*

**Tests:** `tests/quest01_shader.cpp`

- [x] Request a 24-bit depth buffer before creating the window (SDL's default is only 16)
- [ ] Handle window resizing, so the viewport follows the real drawable size
- [ ] Put a vertex and a fragment shader in a `shaders/` folder and load them from disk
- [ ] Write a small `Shader` class: compile, link, print errors, set uniforms
- [ ] Draw a triangle with a different colour at each corner
- [ ] Reload shaders when you press `R`, without restarting

**Done when:** you can change a colour in the shader file, press `R` and see it change. A typo in a shader prints an error and keeps the old one running.

<details><summary>Hints</summary>

- Core profile draws nothing unless a VAO is bound.
- The window size and the drawable size differ on Retina screens. Look up `SDL_GL_GetDrawableSize` and `SDL_WINDOW_ALLOW_HIGHDPI`.
- New `.cpp` files in `src/` are built automatically. You don't need to touch `CMakeLists.txt`.
- `dev.sh` runs from the repo root, so `shaders/foo.vert` works as a path. It doesn't watch `shaders/`, so that `R` can do that job.
- OpenGL's debug callback needs 4.3, which macOS doesn't have. Write a `glCheckError()` helper around `glGetError` now.
</details>

### Quest 2: Into the third dimension
*Relearn: model, view and projection matrices, index buffers, depth testing.*

- [ ] Draw a cube using an index buffer
- [ ] Build model, view and projection matrices with GLM
- [ ] Turn on depth testing and back-face culling
- [ ] Make it spin, using delta time rather than frame count

**Done when:** a solid cube spins at the same speed regardless of frame rate, with no faces missing or showing through.

<details><summary>Hints</summary>

- Read the multiplication right to left: `projection * view * model * position`.
- Missing faces usually mean inconsistent winding. Front faces are counter-clockwise by default.
- Black screen? Check that the camera isn't inside the cube, then that the uniforms are set *after* `glUseProgram`.
</details>

### Quest 3: Take flight
*Relearn: view matrix, yaw and pitch, input handling.*

**Tests:** `tests/quest03_camera.cpp`

- [ ] Write a `Camera` class with position, yaw and pitch
- [ ] Mouse look, using SDL's relative mouse mode
- [ ] WASD to move, plus up, down and a speed boost
- [ ] `Esc` releases the mouse
- [ ] Save the camera position on exit and restore it on launch

**Done when:** flying around feels good, and saving a source file puts you back where you were.

<details><summary>Hints</summary>

- Clamp pitch just short of ±90°, or the view flips.
- Read held keys with `SDL_GetKeyboardState`. Events are for single presses.
- Normalise the movement direction, or diagonals are faster.
</details>

### Quest 4: Let there be light
*Relearn: normals, diffuse lighting. New: debug tools.*

- [ ] Add a normal to each vertex
- [ ] Light the cube with one directional sun plus an ambient term
- [ ] Add a wireframe toggle (`glPolygonMode`)
- [ ] Add Dear ImGui, showing frame time and camera position, with a slider for sun direction

**Done when:** you can drag the sun around and watch the cube's faces brighten and darken.

<details><summary>Hints</summary>

- Diffuse light is `max(dot(normal, directionToSun), 0)`.
- ImGui needs its SDL2 and OpenGL3 backends. CMake's `FetchContent` is an easy way to pull it in.
- Show frame time in milliseconds. FPS is misleading when comparing changes.
</details>

---

## Act II: A blocky world

### Quest 5: The first chunk
*New: voxel storage, face culling. This is the heart of the engine.*

**Tests:** `tests/quest05_chunk.cpp`, `tests/quest05_mesher.cpp`

- [ ] Write a `Chunk` class holding 32×32×32 voxels in one flat array
- [ ] Keep it free of OpenGL calls, because it will run on other threads later
- [ ] Write a mesher that turns a chunk into vertices and indices
- [ ] Only emit a face when the neighbouring voxel is air
- [ ] Give each voxel type a colour
- [ ] Show the triangle count in ImGui

**Done when:** a chunk filled with a sphere or sine-wave hills renders in one draw call, and flying inside it shows no hidden interior faces.

<details><summary>Hints</summary>

- Index with something like `x + z*32 + y*32*32`, in one helper function.
- Keep the mesher a plain function: chunk in, vertex list out. You will swap it in Quest 10.
- For now, treat anything outside the chunk as air.
</details>

### Quest 6: Many chunks
*New: coordinate spaces, neighbours, frustum culling.*

**Tests:** `tests/quest06_coords.cpp`, `tests/quest06_world.cpp`, `tests/quest06_borders.cpp`, `tests/quest06_frustum.cpp`

- [ ] Write a `World` that maps chunk coordinates to chunks
- [ ] Write world ↔ chunk ↔ local coordinate helpers, and test them with negative numbers
- [ ] Let the mesher look at neighbouring chunks, so borders have no hidden walls
- [ ] Skip chunks outside the camera's view

**Done when:** a 16×16 grid of chunks has no visible seams, and the drawn-chunk count drops when you look away.

<details><summary>Hints</summary>

- The classic bug: in C++, `-1 / 32` is `0`, not `-1`. You need floor division.
- Frustum culling tests each chunk's bounding box against six planes taken from `projection * view`.
</details>

### Quest 7: Shape the land
*New: noise, octaves.*

**Tests:** `tests/quest07_terrain.cpp`

- [ ] Add a noise library (FastNoiseLite is a single header)
- [ ] Generate a height for each column from several octaves of noise
- [ ] Choose grass, rock or snow by height and slope
- [ ] Expose seed, frequency, octaves and amplitude in ImGui, with a Regenerate button

**Done when:** you can tune sliders until you get hills you like, and the same seed always gives the same world.

<details><summary>Hints</summary>

- Sample noise with *world* coordinates, never local ones, or the chunks won't line up.
- Each octave typically doubles the frequency and halves the amplitude.
</details>

### Quest 8: Endless horizon
*New: streaming, threads. The hardest quest in this act.*

- [ ] Load chunks near the camera and unload distant ones
- [ ] Get that working on one thread first, with a limit on chunks per frame
- [ ] Move generation and meshing to worker threads
- [ ] Send finished meshes back through a queue, and upload a few per frame
- [ ] Free the GPU buffers of unloaded chunks

**Done when:** you can fly in one direction for two minutes with no stutter and no steady memory growth.

<details><summary>Hints</summary>

- OpenGL calls belong on the main thread only. Workers produce plain vertex data.
- A chunk can be unloaded while a worker is still using it. Decide who owns the data before you write any threading code.
- Load nearest chunks first, and use a slightly larger unload radius so chunks on the edge don't flicker in and out.
- Build with `-fsanitize=thread` to hunt for races.
</details>

### Quest 9: Lighten the load
*New: profiling, vertex packing, greedy meshing.*

- [ ] Measure first: time generation, meshing, upload and drawing in a Release build
- [ ] Pack the vertex format into fewer bytes
- [ ] Store single-type chunks (all air, all stone) as one value
- [ ] Write down before and after numbers

**Done when:** you have numbers showing memory and frame time going down.

**Side quests**
- [ ] Greedy meshing: merge neighbouring faces. A great exercise, but Quest 10 replaces this mesher.
- [ ] Ambient occlusion at block corners
- [ ] Click to break and place blocks

---

## Act III: Real terrain

### Quest 10: Break the cubes
*New: density fields, isosurfaces. This is where it stops looking like Minecraft.*

- [ ] Store a density per voxel (how far inside or outside the ground it is) alongside its material
- [ ] Write a second mesher using **Surface Nets**
- [ ] Compute smooth normals from the density gradient
- [ ] Fix the seams between chunks
- [ ] Keep the blocky mesher behind a toggle, for comparison

**Done when:** you can switch the same world between blocky and smooth, with no cracks in either.

<details><summary>Hints</summary>

- Surface Nets puts one vertex in each cell the surface crosses, then joins neighbouring cells. It is simpler than Marching Cubes and has no big lookup tables.
- Density must change *gradually* near the surface. Plain 0 or 1 values give you blocky steps again.
- For seams, give the mesher an extra border of samples from neighbouring chunks.
</details>

### Quest 11: Sculpt a landscape
*New: domain warping, ridged noise, erosion.*

- [ ] Ridged noise for mountain ranges
- [ ] Domain warping, to break up the obvious noise look
- [ ] A low-frequency mask that decides where plains, hills and mountains go
- [ ] 3D noise for overhangs and cliffs
- [ ] Simulate hydraulic erosion on a heightmap, then build density from it

**Done when:** you take a screenshot and someone can tell what kind of place it is.

<details><summary>Hints</summary>

- Erosion needs to see the whole map, so it can't run per chunk. Pick a fixed world size (4 km × 4 km is a good start), erode it once, and save the result.
- Prototype on a top-down heightmap image. It is far quicker than rebuilding 3D chunks.
</details>

### Quest 12: Dress the ground
*New: triplanar mapping, texture arrays.*

- [ ] Triplanar texturing, since smooth voxels have no natural UVs
- [ ] A texture array with grass, rock, gravel, moss and snow
- [ ] Blend materials by slope, height and noise
- [ ] Normal maps for close-up detail
- [ ] Break up visible tiling in the distance

**Done when:** cliffs look like rock without stretched textures, and distant hills show no repeating grid.

### Quest 13: See for miles
*New: level of detail. The key to the big vista.*

- [ ] Mesh distant chunks at half, quarter and eighth resolution
- [ ] Hide cracks where detail levels meet
- [ ] Push the view distance to 2 km or more
- [ ] Fix any depth flickering in the distance

**Done when:** you can see a mountain 2 km away, fly to it without obvious popping, and hold 60 FPS.

<details><summary>Hints</summary>

- Skirts (small vertical flaps on chunk edges) are the easiest way to hide cracks. Transvoxel is the thorough way.
- Depth precision depends mostly on the near plane. Moving it from 0.01 to 0.5 helps far more than pulling in the far plane.
- Reversed-Z is the usual modern fix, but it relies on `glClipControl` (OpenGL 4.5). Logarithmic depth works on 4.1.
</details>

---

## Act IV: Atmosphere

Most of the *Death Stranding* feel comes from here, not from extra geometry.

### Quest 14: Air and sky
- [ ] Render to an HDR framebuffer, then tonemap
- [ ] Draw a sky gradient that responds to the sun
- [ ] Distance fog tinted to match the sky
- [ ] Height fog that settles in valleys
- [ ] A time-of-day slider

**Done when:** distant mountains fade into the sky in layers, and sunrise looks different from noon.

### Quest 15: Shadows
- [ ] A basic shadow map for the sun
- [ ] Cascades, for sharp shadows nearby and coverage far away
- [ ] Soft edges, with no shimmering as the camera moves

**Done when:** a low sun throws long mountain shadows across a valley, and they stay stable as you fly.

### Quest 16: Water
- [ ] A water surface at sea level, then lakes
- [ ] Rivers that follow the channels from your erosion map
- [ ] Fresnel, depth-based colour and moving normal maps
- [ ] Foam where water meets land

**Done when:** you want to stand by the river for a minute.

### Quest 17: Life and weather
- [ ] Scatter rocks and grass using instancing
- [ ] Place them by slope, height and material
- [ ] Wind movement in the grass
- [ ] Rain or snow, with wetter and darker ground

**Done when:** the world doesn't look empty at walking height.

**Side quests**
- [ ] Screen-space ambient occlusion
- [ ] Volumetric clouds
- [ ] Light shafts

---

## Act V: World builder

### Quest 18: Shape it by hand
- [ ] Cast a ray from the camera to find the terrain point you're aiming at
- [ ] Brushes to raise, lower, smooth and paint
- [ ] Remesh only the chunks an edit touched
- [ ] Undo and redo

**Done when:** you can carve a mountain pass, and it feels instant.

### Quest 19: Keep your worlds
- [ ] Save the seed, the settings and only the *edited* chunks
- [ ] Load a world by name
- [ ] Walk mode, with gravity and terrain collision
- [ ] Photo mode: hide the UI, adjust field of view, save a screenshot

**Done when:** you build a place, close the engine, come back tomorrow and walk through it.

---

## Field notes

**What macOS limits you to (OpenGL 4.1).** If a tutorial uses any of these, look for the older equivalent:

| Not available | Use instead |
|---|---|
| Compute shaders, SSBOs | CPU threads, uniform buffers, texture buffers |
| `glCreateBuffers` and similar (DSA) | `glGenBuffers` plus bind |
| `layout(binding = N)` in shaders | Set it from C++ |
| Debug callback | `glGetError` |

**References**
- [learnopengl.com](https://learnopengl.com): Acts I and IV
- [0fps.net](https://0fps.net): voxel meshing, greedy meshing and Surface Nets
- [iquilezles.org](https://iquilezles.org/articles/): noise, domain warping and fog
- [transvoxel.org](https://transvoxel.org): joining detail levels in smooth voxel terrain
- *Red Blob Games*: thinking about terrain generation from noise

**Rules of the road**
1. Get it working, then measure, then make it fast.
2. Check performance in Release (`BUILD_TYPE=Release ./scripts/dev.sh`). Debug builds are many times slower.
3. Change one thing at a time when the screen goes black.
4. Take a screenshot at the end of each quest. You'll want them later.
