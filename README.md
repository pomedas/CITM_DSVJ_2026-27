# L16 — UI System (Solution)

**Video Game Development (804237 DESVJ) · CITM UPC**

The completed version of `L16_UI_System`. Builds on `L15_Load_Save_Solution`. All
the TODOs are filled in: there is a button on the screen, it changes colour with
the mouse, and clicking it writes a message in the log.

## The idea

> **The element knows how it looks. The module that created it knows what it means.**

- **`UIManager` owns the elements.** It is a module, like the `EntityManager`: it
  creates them, updates them and draws them.
- **`UIElement` is the base class, `UIButton` the first control.** Logic goes in
  `Update()`, rendering in `Draw()`, the same split as the entities.
- **The observer.** `CreateUIElement()` receives a `Module*`. When the button is
  clicked it calls `OnUIMouseClickEvent()` on that module. The button does not
  know what the `Scene` will do, and the `Scene` does not look at the mouse.
- **The UI is in screen space.** It does not move with the camera. The mouse
  position is already divided by the window scale, so it is compared with the
  bounds as it is.
- **Registration order is draw order.** `uiManager` is registered after the
  modules that draw the game and before `render`.

## Text

SDL cannot write text by itself: this branch adds **SDL3_ttf**. A font file is
turned into an image of the text, which is drawn like any other texture.

- The font path is in `config.xml`, under `<render>`.
- The font **size** is a parameter: each element can have its own.
- The **natural size** of a text is the size of that image. It depends on the
  words and on the font size. `GetTextSize()` returns it before drawing.

The font is *Kenney Future*, CC0 (see `Assets/Fonts/License.txt`).

| Key | What it does |
|---|---|
| **Left click** | on the button: click it. On the map: move the enemy (L13) |
| **F1** | physics debug draw |
| **F5** / **F6** | save / load the game |
| **R**, **J**, **K**, **B**, **N**, **M** | the L13 pathfinding keys, unchanged |
| **Esc** | quit |

## What each TODO does

| Marker | File | Answer |
|---|---|---|
| `L16: TODO 1` | `Scene.h`, `Scene.cpp` `Start()` | A `std::shared_ptr<UIButton>` member, filled by casting what `CreateUIElement()` returns, with `this` as observer |
| `L16: TODO 2` | `UIManager.cpp` `CreateUIElement()` | A `switch` on the type creates a `UIButton`, then sets `observer` and `fontSize` and pushes it into `UIElementsList` |
| `L16: TODO 3` | `UIButton.cpp` `Update()` | Hit test against `bounds`: `FOCUSED`, `PRESSED` while held, `NORMAL` outside |
| `L16: TODO 4` | `UIButton.cpp` `Draw()` | A `switch` on the state draws the rectangle |
| `L16: TODO 5` | `UIButton.cpp` `Update()`, `Scene.cpp` `OnUIMouseClickEvent()` | `NotifyObserver()` on release inside the bounds; the `Scene` logs the id |
| `L16: TODO 6` | `UIButton.cpp` `Draw()` | The label is centred with `GetTextSize()` and written with `DrawText()` |

Also in this branch, without a TODO: `Enemy.cpp` asks
`UIManager::IsMouseOverUI()`, so a click on the button no longer moves the enemy.

Given, not written by students:

- `UIElement.h`, and the declarations and empty classes of `UIButton` and
  `UIManager`.
- `Module::OnUIMouseClickEvent()`, and the `uiManager` module in `Engine`.
- `Render`: loading and closing the font, `DrawText()`, `GetTextSize()` and
  `SetFontSize()`.
- `UIManager::IsMouseOverUI()`, which tells whether the mouse is on the UI.
- `vcpkg.json` (adds `sdl3-ttf`), `config.xml`, the font and the project files.

## Build

Open `PlatformGame.sln`, select **x64**, build and run. The first build takes a
few minutes: vcpkg compiles SDL3_ttf and FreeType.

Once the TODOs are done:

1. Move the mouse over the button, then hold the left button. It has three colours.
2. Release over the button. The log shows the id.
3. Press on the button, move away and release. Nothing is logged.
4. Walk with the player. The button stays where it is on the screen.
5. Set `scale="2"` in `config.xml`. The button and its label grow together.

## Read the code

`UIElement::NotifyObserver()` and `Module::OnUIMouseClickEvent()`. Then
`Render::DrawText()`: how a string ends up on the screen.

## Homework

- Add a second button with another id and font size, and tell them apart in
  `OnUIMouseClickEvent()`.
- Make the button save the game, like **F5**.
- Put one button into the `DISABLED` state. What changes?
- Why does the enemy need to ask `IsMouseOverUI()`? Why is it not enough for the
  button to remember that it was clicked?
- Compare this branch against `L16_UI_System`: the diff should be the TODO
  bodies, `Enemy.cpp` and this README.

## Reference

- SDL3_ttf — <https://wiki.libsdl.org/SDL3_ttf>
- Kenney Fonts — <https://kenney.nl/assets/kenney-fonts>
