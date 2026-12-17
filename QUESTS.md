# Quest Log: Voxel Terrain Engine

**Main quest:** a lightweight engine that renders natural landscapes as small blocks floating in the dark, like the map screen in *Death Stranding 2*. Terrain only: no buildings or roads.

**The vision: an atlas of block-built places.** Import real elevation data and render it in that style (see [the target look](#the-target-look)). Start with chosen places on every continent, then fictional ones like the Shire, then maybe other planets. The plan is in [Act VI](#act-vi-the-atlas).

**How to use this**
- Go in order within each act (see **The route** below for the order of acts). Each quest ends with something you can see on screen.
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

**The route:** Acts I and II are the basics, and everything needs them. **Then go straight to Act VI**, which only depends on those two. Acts III to V are upgrades to pick from whenever the atlas needs them. The atlas doesn't need smooth terrain (Quest 10), a sky (Quest 14) or weather (Quest 17).

| Act | Quests | You end up with |
|---|---|---|
| I. Relearn the craft | 1–4 | A lit cube you can fly around |
| II. A blocky world | 5–9 | Endless hills streaming in around you |
| III. Real terrain | 10–13 | Smooth mountains out to the horizon |
| IV. Atmosphere | 14–17 | The mood |
| V. World builder | 18–19 | A tool for making maps |
| **VI. The atlas** | 20–27 | Real and fictional places, built from blocks |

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
- Keep the mesher a plain function: chunk in, vertex list out. That makes it easy to test and to swap.
- For now, treat anything outside the chunk as air.
</details>

**Side quest**
- [ ] First taste of the target look: darken the edges of every block in the fragment shader, so each one reads as a separate cube. Black background, one warm light. Quest 24 has hints.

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
- **Atlas prep:** let `World` ask *something* for heights and materials, without knowing it's noise. In Act VI a real map takes its place.
- **Atlas prep:** don't assume one voxel is one metre, or that the ground is never below `y = 0`.
- Each octave typically doubles the frequency and halves the amplitude.
</details>

### Quest 8: Endless horizon
*New: streaming, threads. The hardest quest in this act.*

**Optional for the atlas:** its maps are a fixed size that fits in memory. You can skip this quest and come back if building a map takes too long.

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
- [ ] Greedy meshing: merge neighbouring faces. **Recommended for the atlas**, which stays blocky.
- [ ] Ambient occlusion at block corners. **Recommended for the atlas**: it makes blocks look solid.
- [ ] Click to break and place blocks

---

## Act III: Real terrain

### Quest 10: Break the cubes (optional)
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

- [ ] Triplanar texturing, since smooth voxels have no natural UVs (blocky ones can skip this)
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

## Act VI: The atlas

**Start after:** Act II. Nothing here needs Acts III to V.

**We build this one together.** It has more moving parts than the engine alone: outside data, map projections, a file format and an art style. Each quest opens with a short planning chat, and **Decide together** lists what to settle in it. As a starting split, Claude takes the Python importer and the tests, and you take the C++ engine side.

### How it fits together

```
 raw map data          importer (Python)        baked map           engine (C++)
 elevation      --->   crop, reproject,   --->  heights +     --->  chunks, mesher,
 land cover            resample, clean up       materials +         camera, look
                                                a small info file
```

The importer runs once per place, offline. The engine only reads the small baked file, so it stays lightweight and never needs to know about GeoTIFFs or projections. A fictional place or a planet is just another way to produce a baked map.

### The target look

References: [area](pics/ds2-area.jpg), [rocky](pics/ds2-rocky.png), [sandy](pics/ds2-sandy.png)

| What the pictures show | How we get it |
|---|---|
| Small cubes with a thin dark gap around each one | Drawn in the fragment shader, not as extra geometry |
| Slopes that read as rows of terraces | Comes free from rounding heights to whole blocks |
| One warm, low light, with dark sides | Directional light, very low ambient, ambient occlusion |
| Colours that are mottled, never flat: sand, rust, olive | Land cover + slope + noise + a small shift per block |
| Lone dark blocks dotted about, as rocks and shrubs | Scattered one-block details |
| Flat, almost black water with a soft pale shoreline | A water material, plus distance to the shore |
| No sky. The land sits in a black void, with ragged edges | Black background, vignette, blocks thinning out at the border |
| Seen from above at an angle, with zoom and rotate | A map camera |

**Leaving out:** buildings, walls, roads, routes, icons and the game's menus.

**Keeping it light**
- The camera has a closest and a furthest zoom, so we only need to look good in that range.
- The land is a surface with no caves, so we only build the blocks you can see.
- Maps are a fixed size that fits in memory. No endless streaming needed.

### The idea that makes it work: scale

Free global elevation data has one sample about every 30 metres.

| One voxel is | A 31 km square is | Good for |
|---|---|---|
| 30 m | 1,024 × 1,024 columns | A whole landscape seen from above, like the references |
| 1 m | 30,720 × 30,720 columns | Walking around, but the data has no detail between samples, so you'd have to invent it |

**The plan:** 30 m voxels, seen from above. It matches both the data and the references, and a 1,024 × 1,024 map is only about 2 MB of heights. The game's own blocks clearly cover less ground than that, so ours will show bigger landscapes with the same texture. Get 512 × 512 working first.

### Quest 20: Plan the expedition
*Mostly settled already. Every later quest depends on these answers.*

- [x] Collect reference screenshots (in `pics/`)
- [x] Choose the view: the map screen, from above, with limited zoom
- [x] Choose the contents: terrain and natural landscape only
- [ ] Confirm the size: 30 m voxels, 1,024 × 1,024 columns
- [ ] Choose the first place

**Decide together:** the first place.
- **Mount Fuji** is the easiest to check: one unmistakable shape with a well-known height (3,776 m).
- **The Grand Canyon** is closest to the references: sand, rust, terraces and a river.

The quests below say Fuji. Swap it if you choose differently.

**Done when:** every box above is ticked.

### Quest 21: The importer
*New: GeoTIFF, map projections, file formats.*

- [ ] A script that takes a place (centre, size, voxel size) and downloads the data it needs
- [ ] Reproject from latitude and longitude to a flat grid in metres, then crop and resample
- [ ] Handle missing samples and sea
- [ ] Lightly smooth out spikes, since this data includes buildings and treetops
- [ ] Write a baked map: a small readable info file plus raw 16-bit heights
- [ ] Also write a preview PNG, to check results without the engine
- [ ] Keep raw downloads out of git

**Decide together:** the baked map's exact layout. It's the contract between the two halves, so we write it down and test both sides against it.

**Done when:** the preview looks like Fuji, and its highest point is close to 3,776 m.

<details><summary>Hints</summary>

- A degree of longitude shrinks towards the poles. Skip the reprojection and Fuji comes out stretched.
- Image rows run north to south. Decide once which way north points in the engine, or the map will be mirrored.
- Copernicus is a *surface* model, so it includes treetops and buildings. Choosing places away from cities avoids most of the problem.
- Ocean tiles don't exist in the Copernicus set, so a missing tile usually means sea.
</details>

### Quest 22: Touchdown
*New: loading external data, vertical scale, map controls.*

**The map**
- [ ] Load a baked map and reject damaged files with a clear message
- [ ] Use it for heights in place of noise, through the same interface
- [ ] Stop cleanly at the edges of the map
- [ ] Only build the blocks that can be seen
- [ ] A vertical exaggeration slider

**The map camera**

| Action | Mouse | Keyboard |
|---|---|---|
| Move across the map | Left drag | WASD |
| Rotate and tilt | Right drag | Q / E, R / F |
| Zoom | Wheel | + / - |
| Reset the view | | Home |
| Switch to the fly camera, for debugging | | Tab |

- [ ] A camera that orbits a point on the ground
- [ ] Limit zoom and tilt, and keep that point on the map
- [ ] Zoom towards the mouse pointer
- [ ] Move faster when zoomed out
- [ ] Ease into every movement, so it glides

**Done when:** you can glide around Fuji and recognise it, you can't get lost or go underground, and noise worlds still work.

<details><summary>Hints</summary>

- At 30 m per voxel, gentle land turns into wide flat steps. Try 1.5× to 3× vertical exaggeration.
- Exaggerate when building chunks, not in the file, so the slider doesn't need a re-import.
- Store the target point, distance, yaw and tilt, and work out the camera position from those. Never store the position itself.
- Multiply the distance when zooming instead of adding to it, or it feels too slow far out and too fast up close.
- `R` already reloads shaders, so move one of them.
- If it's slow, measure first. Then greedy meshing, then Quest 13.
</details>

### Quest 23: True colours
*New: land cover data, palettes.*

- [ ] Import land cover at the same grid as the heights
- [ ] Map the natural classes (trees, grassland, bare ground, snow, water and so on) to voxel materials
- [ ] Replace built-up areas and cropland with the natural land around them
- [ ] Move materials out of the `enum` and into a palette that each place can change
- [ ] Mottle the colours with slope, noise and a small shift per block
- [ ] Scatter lone dark blocks as rocks and shrubs, more on rough ground
- [ ] Flat, nearly black water with a soft pale shoreline

**Decide together:** how close to stay to the references' sand, rust and olive when a place is really green or white.

**Done when:** vegetation, snow and water are where they should be, and no area looks like one flat colour.

<details><summary>Hints</summary>

- Work out the per-block colour shift in the fragment shader, from the block's position. Storing it in vertices would stop greedy meshing from merging faces.
- Work out distance to the shore in the importer, and save it with the map.
- If land cover looks too plain, satellite imagery is the next step up. Check its licence first.
</details>

### Quest 24: The showpiece
*New: presentation. This is where it becomes the target look.*

- [ ] Thin dark gaps around every block, fading out with distance
- [ ] Ambient occlusion where blocks meet
- [ ] One warm, low sun with dark shaded sides, then shadows (Quest 15)
- [ ] Black background and a vignette
- [ ] Ragged map edges, where blocks thin out into the dark
- [ ] Anti-aliasing
- [ ] An animated build-up, with blocks rising into place
- [ ] Optional: contour lines, or a scanner sweep

**Done when:** your screenshot next to `pics/ds2-sandy.png` looks like it belongs to the same family.

<details><summary>Hints</summary>

- For the gaps, `fract()` of the position tells you how close a pixel is to the edge of its block. It also works on merged faces.
- Thousands of thin lines far away turn into shimmering patterns. You can see some in the references. Use `fwidth()` to fade the gaps out as blocks get small on screen. The furthest zoom limit helps too.
- Change one thing at a time and compare with the reference at the same camera angle.
</details>

### Quest 25: Seven continents
*New: content pipeline, menus.*

- [ ] Describe each place in a small file: name, centre, size, exaggeration, palette, best camera angle
- [ ] One command to bake every place
- [ ] A menu for picking a place, with a smooth transition
- [ ] Show the data credits on screen

| Continent | Suggestion | Why |
|---|---|---|
| Asia | Mount Fuji, Japan | The first place |
| North America | Grand Canyon, USA | Cut *into* the land, with natural layers |
| South America | Torres del Paine, Chile | Spires, glaciers and lakes |
| Europe | Lauterbrunnen, Switzerland | A deep valley between huge walls |
| Africa | Kilimanjaro, Tanzania | A lone giant on a plain |
| Oceania | Flinders Ranges, Australia | Ridged desert, and a nod to the game's setting |
| Antarctica | Ross Island | A volcano in the ice |

**Done when:** adding an eighth place means writing one small file and no code.

### Quest 26: There and back again
*New: making terrain for places that don't exist.*

- [ ] Bake the Shire from an existing fan-made Middle-earth elevation model
- [ ] Smooth it and add detail, since the Shire is gentle and the source is coarse
- [ ] Shape the natural landmarks by hand: the Hill, the Water, Bywater Pool, the Party Tree, Woody End
- [ ] A way to build a place from a painted heightmap and material map, for worlds with no data

**Decide together:** how faithful to be to the book's maps, and whether landmarks are sculpted in the engine (Quest 18) or painted in an image editor.

**Done when:** someone who knows the books recognises it without a label, and without any hobbit-holes.

<details><summary>Hints</summary>

- Nothing new should be needed in the engine. If it is, the baked map format is missing something.
- The Shire is small next to the real places, so try a smaller voxel size.
</details>

### Quest 27: Other worlds (optional)
- [ ] Olympus Mons or Valles Marineris on Mars
- [ ] A lunar crater, such as Tycho or Copernicus
- [ ] Per-world sky, light and palette, with no water or plants

**Done when:** Mars sits in the menu next to Fuji, using the same importer.

<details><summary>Hints</summary>

- Global Mars and Moon data is coarser, at about 200 m and 118 m per sample. That still suits these features: Olympus Mons is roughly 600 km wide.
- These files are huge (about 11 GB and 8 GB). See if the importer can read only the part it needs before downloading a whole file.
- Mars has no sea level. Heights are measured from a reference surface, so many are negative.
</details>

### Data sources

Checked December 2026. Check the licence again before sharing anything publicly.

| Source | Use | Detail | Terms |
|---|---|---|---|
| [Copernicus GLO-30](https://registry.opendata.aws/copernicus-dem/) | Earth elevation | ~30 m | Free, needs a credit notice. No account needed |
| [ESA WorldCover 2021](https://worldcover2021.esa.int/download) | Earth land cover | 10 m | CC BY 4.0. No account needed |
| [Middle-earth DEM, William & Mary](https://scholarworks.wm.edu/asoer/3) | The Shire | 50 m | CC BY-NC-SA 4.0: **non-commercial**, share alike |
| [Mars MOLA/HRSC blend](https://astrogeology.usgs.gov/search/map/mars_mgs_mola_mex_hrsc_blended_dem_global_200m) | Mars elevation | 200 m | Check on the page |
| [Moon LOLA](https://astrogeology.usgs.gov/search/map/moon_lro_lola_dem_118m) | Moon elevation | 118 m | Public domain |

Middle-earth names and places also belong to their rights holders. A personal project is one thing, but look into it before publishing or selling anything with the Shire in it.

### What could go wrong

| Risk | Plan |
|---|---|
| The format keeps changing and breaks both halves | Agree on it in Quest 21, give it a version number, and test both sides |
| Real terrain looks dull at this scale | Vertical exaggeration, palette and lighting. Try them on Fuji before adding places |
| Whole maps are too slow to draw | Measure in Quest 22, then greedy meshing, tighter zoom limits, then Quest 13 |
| Block gaps shimmer when zoomed out | Fade them with distance, add anti-aliasing, limit the furthest zoom |
| Too many places, none finished | Take Fuji all the way through Quest 24 before starting a second place |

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
