# L17 — Scene Manager

**Video Game Development (804237 DESVJ) · CITM UPC**

Builds on `L16_UI_System_Solution`. Until now the game is a single level that
starts straight away. Today it gets a main menu and a second level. Check
`L17_SceneManager_Solution` once you're done, or if you get stuck.

As it comes, the branch runs like L16, without the button: its creation is
commented out in `Scene::Start()`, ready to move to the main menu. The menu and
the keys **0**, **1** and **2** appear as you complete the TODOs.

## The idea

> **One `Scene` module, one `SceneID`, and a condition for each scene.**

- **`currentScene`** says what is running. `Update()`, `PostUpdate()` and the UI
  events look at it and call the functions of that scene.
- **Every scene has a `Load` and an `Unload`.** `Load` creates its music, map,
  entities and buttons. `Unload` destroys everything `Load` created.
- **`ChangeScene()` is always the same:** unload, change the id, load.
- **The change is deferred.** A click arrives while the `UIManager` is walking its
  list of elements. Changing scene there would clear the list under its feet, so
  the scene only writes down the request, and `PostUpdate()` applies it.

| Scene | Music | Content |
|---|---|---|
| `MAIN_MENU` | `retro-gaming-short-248416.wav` | the **Play** button |
| `LEVEL1` | `level-iv-339695.wav` | `MapTemplate.tmx` and its entities |
| `LEVEL2` | `that-8-bit-music-322062.wav` | `MapTemplateLevel2.tmx` and its entities |

## Keys

| Key | What it does |
|---|---|
| **Left click** | on **Play**: start. On the map: move the enemy (L13) |
| **1** | in level 2: go to level 1 |
| **2** | in level 1: go to level 2 |
| **0** | in a level: back to the main menu |
| **F1** | physics debug draw |
| **F5** / **F6** | in a level: save / load the game |
| **R**, **J**, **K**, **B**, **N**, **M** | the L13 pathfinding keys, unchanged |
| **Esc** | quit |

Use the number row, not the numeric keypad.

## The TODOs

| Marker | File | What to write |
|---|---|---|
| `L17: TODO 1` | `Scene.h` | The values of `SceneID`, and a `currentScene` member |
| `L17: TODO 2` | `Scene.h`, `Scene.cpp` | `LoadScene()`, `UnloadCurrentScene()`, `ChangeScene()`, the first load in `Start()`, and the conditions on `currentScene` in `Update()`, `PostUpdate()` and the UI event |
| `L17: TODO 3` | `Scene.h`, `Scene.cpp` | The main menu: music, the **Play** button, its click, and the deferred change in `PostUpdate()` with the two members it needs: the requested scene and a flag |
| `L17: TODO 4` | `Scene.h`, `Scene.cpp` | Level 1: load, unload, camera keys in `UpdateLevel1()`, scene and save keys in `PostUpdateLevel1()` |
| `L17: TODO 5` | `Scene.h`, `Scene.cpp` | Level 2, with the same four functions |

You declare the functions in `Scene.h` and write them in `Scene.cpp`, under the
heading with the same TODO number.

The game starts in the main menu after TODO 3, and **Play** works after TODO 4.

## Given, not written by students

- `Map::CleanUp()` destroys the colliders and clears the object layers.
- `UIManager::CleanUp()` empties its list of elements.
- The level 2 map and the two new music files.

## Build

Open `PlatformGame.sln`, select **x64**, build and run.

## Homework

- Add an intro screen that goes to the main menu after three seconds.
- Make **F6** change to the level that was saved before loading it. The map name
  is in `<scene map="...">`; see the comment in `Scene::LoadState()`.
- Add a **Load game** button to the main menu.
- Keep the player's score when changing level. Where would you store it?
