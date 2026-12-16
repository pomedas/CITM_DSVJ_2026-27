# L18 — Profiling

**Video Game Development (804237 DESVJ) · CITM UPC**

Builds on `L17_SceneManager_Solution`. Until now we have judged the speed of the
game by looking at the FPS in the window title. Today we measure where the time
goes, frame by frame. Check `L18_Profiling_Solution` once you're done, or if you
get stuck.

This branch runs like L17, plus one key: **L** leaks memory on purpose, for you to
find with the profiler. It contains **no profiling code**: you add it.

## The idea

> **Do not guess what is slow. Measure it.**

A profiler answers one question: *which part of my frame costs the most?* We use
two tools, and they answer different questions:

| Tool | What it shows | Use it for |
|---|---|---|
| **Tracy** | What your code does **over time**: how long each function takes, frame by frame, and the memory allocations you report to it | Slow frames, expensive functions, allocations |
| **RenderDoc** | What the **GPU holds in one captured frame**: textures, draw calls, buffers | Texture leaks, what is really drawn |

A texture that is never unloaded is not a time problem, so Tracy will not show it.
That is a RenderDoc question.

## You install Tracy yourself

Tracy is not in this branch. Adding it is the lecture:

1. **The dependency.** In the folder of `vcpkg.json`, run `vcpkg add port tracy`.
   Then pin its version by adding this entry to `overrides` in `vcpkg.json`:
   ```json
   { "name": "tracy", "version": "0.11.1", "port-version": 2 }
   ```
2. **The build settings.** In *Project Properties*, for **every** configuration you
   will profile:
   - add `TRACY_ENABLE` and `TRACY_IMPORTS` to
     *C/C++ > Preprocessor > Preprocessor Definitions* (`TRACY_IMPORTS` because
     vcpkg builds Tracy as a DLL)
   - add `/Zc:preprocessor` to *C/C++ > Command Line > Additional Options*
3. **The instrumentation.** Add the Tracy macros at the places marked with a TODO.
4. **The allocations.** Add `src/TracyMemory.cpp` to the project (TODO 5).

### The Tracy version

The override above makes vcpkg install **Tracy 0.11.1**. The Tracy **server**
(the profiler window) must be exactly the same version: **0.11.1**. A server of
another version cannot read what the game sends, so download the 0.11.1 release
from the Tracy repository, not the latest.

## The TODOs

| Marker | File | What to write |
|---|---|---|
| `L18: TODO 1` | `Engine.cpp` `Update()` | The macro that marks the beginning of the main loop |
| `L18: TODO 2` | `Engine.cpp` | The macro that profiles a function, in `PrepareUpdate()`, `FinishUpdate()`, `PreUpdate()`, `DoUpdate()` and `PostUpdate()` |
| `L18: TODO 3` | `Map.cpp` `PostUpdate()` | Profile drawing the map. Then make the map wider in Tiled and compare |
| `L18: TODO 4` | `EntityManager.cpp`, `Player.cpp`, `Enemy.cpp`, `Item.cpp`, `Pathfinding.cpp` | Profile the entities: update and draw, the player, the item, the enemy and its pathfinding, one expansion of the A* search and `DrawPath()` |
| `L18: TODO 5` | `TracyMemory.cpp` | Add the file to the project so Tracy can track allocations |

Every marker is a comment inside the function. The files do not include Tracy yet:
add `#include "tracy/Tracy.hpp"` where you need it, after step 1.

The map is drawn in `Map::PostUpdate()` and `Pathfinding` is not a module (it has
no `Update()`): `PropagateAStar()` and `DrawPath()` are the two functions that
cost per frame.

## Given, not written by students

- `src/TracyMemory.cpp`: it replaces the global `operator new` / `operator delete`
  so every allocation is reported to Tracy, with a call stack 12 levels deep. It
  is **not** in the project: it needs Tracy, so it only compiles after step 1.
  Adding it is TODO 5.
- A deliberate memory leak in `Scene::UpdateLevel1()`: each press of **L**
  allocates 1 MB that is never deleted.

## Keys

| Key | What it does |
|---|---|
| **Left click** | on **Play**: start. On the map: move the enemy (L13) |
| **1** | in level 2: go to level 1 |
| **2** | in level 1: go to level 2 |
| **0** | in a level: back to the main menu |
| **F1** | physics debug draw |
| **L** | in level 1: leak 1 MB of memory |
| **F5** / **F6** | in a level: save / load the game |
| **R**, **J**, **K**, **B**, **N**, **M** | the L13 pathfinding keys, unchanged |
| **Esc** | quit |

## Build

Open `PlatformGame.sln`, select **x64**, build and run. The first build after
`vcpkg add port tracy` takes a few minutes: vcpkg compiles Tracy.

To profile: run the Tracy server (0.11.1), then run the game and press *Connect*.

## Homework

- Profile a frame in the main menu and in level 1. Which function grows?
- Press **J**, **K** and **B** on the same map. Which search costs more per frame?
- Make the map twice as wide in Tiled. Which zone grows, and by how much?
- Use the allocations view: which part of the game allocates every frame?
- Press **L** a few times in level 1. Find the leak in Tracy: which line made it?

## Reference

- Tracy Profiler — <https://github.com/wolfpld/tracy>
- RenderDoc — <https://renderdoc.org>
