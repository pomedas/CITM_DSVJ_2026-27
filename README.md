# L16 — UI System

**Video Game Development (804237 DESVJ) · CITM UPC**

Builds on `L15_Load_Save_Solution`. Today the game gets its first piece of user
interface: a button with a label, drawn on top of the game, that tells the
`Scene` when it is clicked. Check `L16_UI_System_Solution` once you're done, or
if you get stuck.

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
| **Left click** | on the button: click it. Anywhere on the map: move the enemy (L13) |
| **F1** | physics debug draw |
| **F5** / **F6** | save / load the game |
| **R**, **J**, **K**, **B**, **N**, **M** | the L13 pathfinding keys, unchanged |
| **Esc** | quit |

## The TODOs

| Marker | File | What to write |
|---|---|---|
| `L16: TODO 1` | `Scene.h`, `Scene.cpp` `Start()` | Declare a button and create it, with the `Scene` as observer |
| `L16: TODO 2` | `UIManager.cpp` `CreateUIElement()` | Create the element and keep it in the list |
| `L16: TODO 3` | `UIButton.cpp` `Update()` | The state of the button, from the mouse |
| `L16: TODO 4` | `UIButton.cpp` `Draw()` | Draw the rectangle of each state |
| `L16: TODO 5` | `UIButton.cpp` `Update()`, `Scene.cpp` `OnUIMouseClickEvent()` | Detect the click, notify the observer and react to it |
| `L16: TODO 6` | `UIButton.cpp` `Draw()` | Write the label with `Render::DrawText()` |

After TODO 4 you see the button, without its label until TODO 6.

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
- Clicking the button also moves the enemy. Why? Stop it with
  `UIManager::IsMouseOverUI()`.

## Reference

- SDL3_ttf — <https://wiki.libsdl.org/SDL3_ttf>
- Kenney Fonts — <https://kenney.nl/assets/kenney-fonts>
