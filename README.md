# L15 — Load and Save Game State (Solution)

**Video Game Development (804237 DESVJ) · CITM UPC**

The completed version of `L15_Load_Save`. Builds on
`L13_Pathfinding_AStar_Solution` (L14 is a work session and has no branch). All
the TODOs are filled in: the entities come from the map, **F5** writes the state
of the world to a file and **F6** rebuilds the world from it.

## The idea

Two files describe the world, and each has one job:

> **The map owns the cast. The save owns the state.**

| | Where the entities come from |
|---|---|
| **New game** | the map's `Entities` object layer (Tiled) |
| **Load** | `savegame.xml` — the old world is destroyed first |

Both paths end in the **same function**, `Scene::CreateEntity(className, x, y)`.
There is no separate "load" way of building an entity, so a loaded game cannot
behave differently from a new one.

Three consequences worth noticing:

- **The save only lists what exists.** A dead enemy is simply absent from
  the file, and a collected item too. There are no entity ids and no "alive"
  flags to keep in sync.
- **`Map` parses, it does not create.** It reads the object layer into plain
  structs (`ObjectGroup`, `MapObject`) and hands them to whoever asks. The
  `Scene` decides what the objects mean.
- **`position` is the centre of the body.** `Draw()` already assumed it. The
  entities used to create their body at `position + half the sprite`, so a saved
  position came back half a sprite lower and to the right every time. They now
  create the body at `position`, and a save/load round trip returns exactly
  where you were.

This is what `savegame.xml` looks like when you are done:

```xml
<savegame>
    <scene map="MapTemplate.tmx"/>
    <entities>
        <entity class="Player" x="612" y="352"/>
        <entity class="Enemy" x="1024" y="416"/>
    </entities>
</savegame>
```

| Key | What it does |
|---|---|
| **F5** | save the game to `savegame.xml` |
| **F6** | load the game from `savegame.xml` |
| **R**, **J**, **K**, **B**, **N**, **M**, **Left click** | the L13 pathfinding keys, unchanged |
| **Esc** | quit |

`savegame.xml` is written to the **working directory**, next to where the game
runs, not into `Assets`. It is in `.gitignore`, so it never gets committed.
Pressing **F6** with no file just logs that there is no saved game and changes
nothing.

## What each TODO does

| Marker | File | Answer |
|---|---|---|
| `L15: TODO 2` | `Scene.cpp` `Awake()` / `Start()`, `Scene.h`, `Player.cpp` `Awake()` | The spawns are deleted: the player and item in `Awake()`, the enemy in `Start()`, the `player` and `enemy` members and the position line in `Player::Awake()`. `Start()` calls `CreateEntitiesFromMap()` right after `Map::Load()` |
| `L15: TODO 2` | `Scene.cpp` `CreateEntity()` | An `if` / `else if` chain maps the class name to the `EntityType` and the config node name; `entityManager->CreateEntity()`, then `SetParameters()` and `position`. An unknown name logs the class and returns `nullptr` |
| `L15: TODO 2` | `Scene.cpp` `CreateEntitiesFromMap()` | `GetObjectGroup("Entities")`, return if it is `nullptr`, then `CreateEntity(object.className, object.x, object.y)` for each object |
| `L15: TODO 2` | `Assets/Maps/MapTemplate.tmx` (in **Tiled**) | An `objectgroup` named `Entities` with three **point** objects — `Player` (300, 300), `Item` (150, 200), `Enemy` (700, 500) — already in the map |
| `L15: TODO 3` | `Scene.cpp` `SaveState()` and `PostUpdate()` | A `pugi::xml_document` with `<savegame>`, `<scene map="..."/>` from `Map::mapFileName` and one `<entity class x y>` per **active** entity, written with `save_file("savegame.xml")`. `PostUpdate()` calls it on **F5** |
| `L15: TODO 4` | `Scene.cpp` `LoadState()` and `PostUpdate()` | `load_file("savegame.xml")` and a `LOG` + `return` if it fails, then `DestroyAll()` and `CreateEntity()` for each `<entity>`. `PostUpdate()` calls it on **F6** |

Given, not written by students:

- `Map.h` / `Map.cpp`: `MapObject`, `ObjectGroup` and `GetObjectGroup()`.
- `EntityManager`: `DestroyAll()` (cleans up every entity, live and pending) and
  `GetEntity(type)`.
- `Scene::GetPlayerPosition()` now asks `GetEntity()` for the player, because the
  `Scene` will no longer keep a pointer to it.
- `config.xml` has an `<item>` section and `Item::Start()` reads its texture from
  it, like the player and the enemy.
- `Enemy::CleanUp()` now releases its physics body, like `Player::CleanUp()` and
  `Item::CleanUp()`.

## Why `DestroyAll()` and not just `clear()`

An entity owns things outside itself: a physics body in Box2D and a texture in
VRAM. Clearing the list drops the `shared_ptr`s but never calls `CleanUp()`, so
those would leak — and the body would still hold a pointer to an entity that no
longer exists, which crashes on the next contact.

That is also why `Enemy::CleanUp()` had to be fixed first. Before today it freed
the texture but forgot the body, and nobody noticed because nothing ever
destroyed an enemy. `DestroyAll()` does.

## Why a loaded entity appears one frame late

`CreateEntity()` does not initialise the entity: it waits in the
`EntityManager`'s pending queue until the next `Update()`, which calls `Awake()`
and then `Start()` on everything in the queue. `LoadState()` runs in
`PostUpdate()`, so the new world shows up on the next frame.

The same queue is why `CreateEntity()` can set `position` **after** creating the
entity: `Start()` has not run yet, so it builds the physics body at the position
you gave it.

## Build

Open `PlatformGame.sln`, select **x64**, build and run. Once the three TODOs are
done:

1. Move the player somewhere new and press **F5**. Open `savegame.xml` next to
   the executable and look at it.
2. Move the player again and press **F6**. It must return to where you saved.
3. Press **F5**, **F6**, **F6**, **F6**. Nothing may move: that is the round trip.
4. Delete `savegame.xml` and press **F6**. The log says there is no saved game.

## Read the code

`Scene::CreateEntity()`, and how `CreateEntitiesFromMap()` and `LoadState()` both
end in it. Then `SaveState()`: it walks `entityManager->entities`, so only what
exists is written.

## Homework

- Compare this branch against `L15_Load_Save` — the diff should be the TODO
  bodies, plus the `Entities` layer in the map.
- Add a **second enemy** in Tiled without touching any C++. Does it show up on a
  new game? Does it survive F5 → F6?
- Misspell the class of one object in Tiled (`Enmy`). What happens, and where do
  you read it?
- The save has a `<scene map="..."/>` node, but `LoadState()` does not read it.
  What would loading do wrong if a save from another map were loaded?
- Right now only the position is saved. What else would a player expect to come
  back after a load? (Assignment 3 asks for more.)
- Why is the `Map` not allowed to create the entities itself?

## Reference

- pugixml manual — <https://pugixml.org/docs/manual.html>
- Tiled manual, *Objects* — <https://doc.mapeditor.org/en/stable/manual/objects/>
