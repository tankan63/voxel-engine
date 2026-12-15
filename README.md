# voxel-engine
a small and efficient voxel engine written by yours truly &lt;3

## Setup

- macOS: `brew install cmake ninja sdl2-compat glm watchexec doctest`
- Debian/Ubuntu: `sudo apt-get install build-essential cmake ninja-build libsdl2-dev libglm-dev doctest-dev` (plus [watchexec](https://github.com/watchexec/watchexec) for live reload)

## Build and run

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/voxel
```

For live development, `./scripts/dev.sh` rebuilds and relaunches the engine every time you save a source file. Set `BUILD_TYPE=Release` for an optimised build.

## Tests

`./scripts/test.sh` builds and runs the unit tests. Add a quest number to run just that quest's tests, and `--watch` to re-run them on every save.
