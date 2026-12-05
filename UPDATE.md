# Update: IDs instead of names, UIText with command binds, console bridge

## What was done

**IDs instead of names**
- `UI` keeps elements in a list (loading order) and looks them up through `UIElementIndex`: by ID in O(1), by name only for configs and commands.
- Layout (`attach` target, `anchor: parent` parent) now works with IDs. A name or an ID written in `attach` is turned into an ID once, after loading. Nothing looks elements up by name or scans the element list every frame any more.
- Names do not have to be unique (a warning is logged). Duplicate IDs or an element without a valid ID are rejected with an error.
- Windows and popups get the ImGui label `name##id`, so equal names never merge into one window.
- Commands take an ID or a name: `ui.open 5`, `ui.toggle Console` (an ambiguous name gives an error with the IDs).

**UIText finished**
- `text` (static string or array of lines), `bind` (commands whose output is shown), `refresh`, `color`, `fontSize`, `layout.horizontal` / `layout.vertical`, `autoscroll`.
- A bound text runs only **read-only commands (queries)**: `UIText` can never change anything.

**Console bridge**
- `ConsoleSink` (spdlog sink) copies every log line into `ConsoleBuffer`.
- `console.get.out [count]` returns the buffer, so `"bind": ["console.get.out"]` shows the log. The commands you type and their results are logged by the executor, so they appear there too.
- Enter in the input (`submitOnEnter`) and the Send button send the typed text to the command queue.

**Queries**
- `RegisterQuery` marks a command as read-only; `CommandExecutor::Query` runs only those and does not log.
- New: `state.value <path>` (just the value, for texts), `console.clear`.

## Files

New (add them to CMake):
- `src/core/ConsoleBuffer.h`, `src/core/ConsoleBuffer.cpp`
- `src/core/ConsoleSink.h`
- `src/ui/UIElementIndex.h`, `src/ui/UIElementIndex.cpp`

Changed:
- `src/application/Application.h/.cpp` — buffer and sink, `UILogic` gets the executor
- `src/application/ApplicationContext.h` — `consoleBuffer`
- `src/command system/CommandRegistry.h/.cpp` — `ReadOnly`, `RegisterQuery`
- `src/command system/CommandExecutor.h/.cpp` — `Query`
- `src/command system/api/CoreAPI.h/.cpp` — `console.get.out` (it was registered with the handler of `close`: a text bound to it would have closed the game), `console.submit [input]`, `console.clear`, queries
- `src/command system/api/DataAPI.h/.cpp` — `state.value`, `state.get` is a query
- `src/command system/api/UIAPI.cpp` — ID or name, list of elements
- `src/ui/UI.h/.cpp` — ID index, `GetElementByID`, `FindByRef`, `ResolveReferences`
- `src/ui/UIElement.h/.cpp` — `AttachToID`
- `src/ui/UIElementParser.h/.cpp` — `attach` as a name or a number; text and input properties are parsed for every text/input (before, only when the element had a `layout`)
- `src/ui/UIElementFactory.cpp` — `text` was not created at all (the `text` branch was missing)
- `src/ui/UILayoutManager.cpp` — lookups by ID
- `src/ui/UILogic.h/.cpp` — `SubmitInput`, `UpdateText`; `HandleInput` removed (drawing moved to the renderer)
- `src/ui/UIRenderer.h/.cpp` — `DrawTextElement`, `DrawInput` (Enter submits), labels `name##id`, popups tracked by ID
- `src/ui/elements/UIText.h/.cpp` — see above; `HorizontalAlign` / `VerticalAlign` are now `enum class`
- `src/ui/elements/UIInput.h/.cpp` — `submitOnEnter`
- `src/config/UI/app/ConsoleWindow.json` — text alpha `255`, `autoscroll`, `refresh`, input `submitOnEnter`
- `src/config/Readme.md`, `ARCHITECTURE.md` (in the root) — updated

## Things that behave differently

- In a text config use `fontSize` for the font size. `size` is the size of the element (`{ "x": .., "y": .. }`).
- `UI::GetElements()` is now a list, not a map by name; `UI::ElementMap` is gone.
- Alpha `0` in a text color means invisible text (the old console config had it).
- Window titles in ImGui changed (`name##id`), so ImGui forgets the positions it saved in `imgui.ini` once. Delete `imgui.ini` if windows look odd after the update.
- `UIElementsList.json` contains `"button"`. It is not needed (buttons are `widget`s) and can be removed.
- The Enter bind (`58` in `Binds.json`) cannot fire while you type in the field (binds are off while a text field has the keyboard). Enter is now handled by the input itself, so that bind is only useful when the field is not active.

## How to apply

1. Unpack the archive over the project (it contains only new and changed files). `ARCHITECTURE.md` goes to the project root, the rest under `src/`.
2. Add the new files to `CMakeLists.txt`:

```cmake
 "src/core/ConsoleBuffer.h"
 "src/core/ConsoleBuffer.cpp"
 "src/core/ConsoleSink.h"
 "src/ui/UIElementIndex.h"
 "src/ui/UIElementIndex.cpp"
```

   Also check that `src/ui/elements/UIText.cpp`, `UIInput.cpp` and their headers are in the list, and that `imgui_stdlib.cpp` is built (a linker error about `InputText(char const*, std::string*, ...)` means it is not).
3. Reconfigure CMake and do a full rebuild.
4. Run. The log should end its start-up part with `UI loaded successfully` and three `API registered` lines.

## How to check

1. Press `~`: the console opens and shows the log lines (including the start-up ones) in green.
2. Type `help` and press Enter: the command list appears in the output.
3. Try: `console.get.out 3`, `state.value /states/app/console`, `ui.list`, `ui.toggle Console`, `echo hello world`.
4. Click Send with some text typed: it runs like Enter.
5. Close the console with the X button, press `~` again: it opens (it does not toggle back).
6. `console.clear` empties the output.
7. Safety check: put `"bind": ["close"]` into a text. It must show `'close' is not a query` and must not close the game.

## What was not verified

There was no SFML, ImGui or nlohmann in the environment, so the project was not built. These parts were compiled and tested with stubs: `ConsoleBuffer` (including threads), `UIElementIndex` (IDs, names, ambiguity, references), `UIText`, the command registry and executor (including `Query`), and the layout (chains in any order, cycles, bad references, `anchor: parent`). `UI.cpp`, the parser, the factory, `UILogic`, `UIRenderer`, `ConsoleSink` and `Application` were written against your real signatures but not compiled. If the compiler complains, send me the message.

Two places depend on library versions:
- `ConsoleSink.h` uses `spdlog::memory_buf_t` and `formatter_` (spdlog 1.x).
- `UIRenderer::DrawTextElement` changes the font size with `SetWindowFontScale` (ImGui before 1.92) or `PushFont(nullptr, size)` (1.92 and later), selected by `IMGUI_VERSION_NUM`.
