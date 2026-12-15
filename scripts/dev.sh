#!/usr/bin/env bash
# Live dev loop: rebuild and relaunch the engine whenever a source file changes.
# If a build fails, the errors are printed and it waits for the next save.
set -euo pipefail
cd "$(dirname "$0")/.."

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE="${BUILD_TYPE:-Debug}"

exec watchexec --restart --clear \
    --watch src --watch include --watch CMakeLists.txt \
    --exts cpp,c,h,hpp,glsl,vert,frag,txt \
    -- 'cmake --build build --target voxel && exec ./build/voxel'
