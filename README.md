# voxel-engine
a small and efficient voxel engine written by yours truly &lt;3

## Setup

- macOS: `brew install cmake ninja sdl2-compat glm watchexec`
- Debian/Ubuntu: `sudo apt-get install build-essential cmake ninja-build libsdl2-dev libglm-dev` (plus [watchexec](https://github.com/watchexec/watchexec) for live reload)

## Build and run

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/voxel
```

For live development, `./scripts/dev.sh` rebuilds and relaunches the engine every time you save a source file. Set `BUILD_TYPE=Release` for an optimised build.
