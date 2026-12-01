# Architecture

This document describes the **current implementation**, not planned features.

## Overview

The framework loads UI configuration and state data from JSON, assigns IDs, builds a UI element tree through a factory, resolves layout, and renders everything through ImGui. User actions are handled by a separate logic layer, so the renderer never touches data directly.

```text
JSON files
    |
    v
ConfigLoader --> DataManager (facade)
                    |
     +--------------+--------------+---------------+
     |              |              |               |
ConfigManager   IDManager     StateManager    UIDataManager
(config paths)  (unique IDs)  (States)        (UI configs + types)
                    |
              ConfigNavigator (recursive JSON search, used by IDManager and UI)
                                   |
                                   v
                                  UI --- UIElementFactory --- UIElementParser
                                   |
                           UIElement collection
                                   |
                  +----------------+----------------+
                  |                                 |
                  v                                 v
           UILayoutManager                      UIRenderer --> UILogic --> DataManager
           (positions)                          (ImGui)        (actions, popup state)
```

## Runtime flow

1. [`main.cpp`](src/main.cpp) initializes SFML and ImGui, creates `DataManager` and calls `Initialize()`, builds the `UI`, creates `UILogic` and `UIRenderer`, then runs the application loop.
2. `DataManager::Initialize()` builds the config map through `ConfigManager` and loads every autoload config by its type via [`ConfigLoader`](src/ConfigLoader.h):
   - `List` — registers the UI block names (`window`, `popUp`, ...) in `UIDataManager`.
   - `States` — loads initial State data into `StateManager`.
   - `UI` — runs `IDManager::CheckIDs` for every registered UI block name, then stores the config in `UIDataManager`.

   The `List` config has to be loaded before the `UI` configs, because `CheckIDs` uses the registered block names. Types are currently taken from an `unordered_map`, so this order is not guaranteed (see [Known limitations](#known-limitations)).
3. `UI::Load()` goes through the stored UI configs and creates elements (see [UI loading](#ui-loading)).
4. Every frame in `main`: `UILayoutManager::Resolve()` updates positions, then `UIRenderer::DrawAll()` draws windows and popups.

## Core components

### Data and configuration (`src/core`)

- [`DataManager`](src/core/DataManager.h) — facade that owns the managers below and runs the loading sequence.
- [`ConfigManager`](src/core/ConfigManager.h) — builds the config map from `ConfigList.json` and gives access to config paths by type.
- [`IDManager`](src/core/IDManager.h) — keeps the set of reserved IDs and normalizes IDs inside UI configs:
  - negative IDs are replaced with a new unique ID;
  - duplicate IDs are shifted to the next free value;
  - a missing ID is generated (the block must have a valid `name`).

  `CheckIDs` modifies the loaded JSON in place, so elements are created with final IDs.
- [`StateManager`](src/core/StateManager.h) — owns State data; States are addressed by JSON Pointer paths (`GetState`, `SetState`, `SwitchState`, `HaveState`).
- [`ConfigNavigator`](src/core/ConfigNavigator.h) — static helpers for recursive JSON search: `FindByKey`, `FindByValue`, `FindBlocks`, `FindMutableBlocks`. A "block" is an array under a given key; each result keeps a pointer to the element and to the object that owns the array.
- [`ConfigLoader`](src/ConfigLoader.h) — JSON file loading and existence checks.

### UI model (`src/ui`)

- [`UI`](src/ui/UI.h) — owns the element collection (`std::unordered_map<name, std::unique_ptr<UIElement>>`) and builds it from the loaded configs.
- [`UIElementFactory`](src/ui/UIElementFactory.h) — `Create(type, config, parentId)` returns a ready element for `window`, `button` or `popUp`, or `nullptr` for an unknown type.
- [`UIElementParser`](src/ui/UIElementParser.h) — applies JSON properties to elements (base properties, button actions).
- [`UIDataManager`](src/ui/UIDataManager.h) — stores UI configs and the list of UI block names.
- [`UIElement`](src/ui/UIElement.h) — abstract base class with shared properties, including `id` and `parentID`.
- [`UIWindow`](src/ui/elements/UIWindow.h) — window element and ImGui window flags.
- [`UIButton`](src/ui/elements/UIButton.h) — button element and its list of State-action paths.
- [`UIPopUp`](src/ui/elements/UIPopUp.h) — popup element; its open state is bound to a State path.

### UI loading

`UI::LoadConfig` processes one config in this order:

1. Checks that the `popUp` and `window` blocks are arrays.
2. Creates all popups.
3. For each window: creates the window, then finds all `widget` blocks inside it recursively and creates them.

The `parentID` of a widget is the `id` of the object that owns its `widget` array, so the hierarchy comes from the JSON structure. Widgets without a `type` are skipped. Element names must be unique: a duplicate name is an error. If any element fails, `UI::Load` clears all elements and returns `false`.

### Logic (`src/ui`)

- [`UILogic`](src/ui/UILogic.h) — the only place where UI events change data:
  - `HandleButton` toggles every boolean State listed in the button's actions;
  - `IsPopupRequested` reads the popup's `open.bind` State;
  - `ClosePopup` sets that State to `false`.

### Layout and rendering (`src/ui`)

- [`UILayoutManager`](src/ui/UILayoutManager.h) — positions attached elements relative to their target (`Right`, `Left`, `Top`, `Bottom`) using padding values.
- [`UIRenderer`](src/ui/UIRenderer.h) — draws windows, their child elements (selected by `parentID`) and popups. It talks only to `UILogic`, not to `DataManager`. Currently only buttons are drawn as widgets.
- [`ImGuiFlagParser`](src/parsers/ImGuiFlagParser.h) — converts configured flag names into ImGui window flags.

## Configuration files

- [`ConfigList.json`](src/config/ConfigList.json) — lists configuration files and their types.
- [`UIElementsList.json`](src/config/UIElementsList.json) — lists UI block names processed by `IDManager` and `UI`.
- [`States.json`](src/config/States.json) — initial State data.
- [`TopPanel.json`](src/config/UI/EditorMode/TopPanel.json) — TopPanel window and its button widget.
- [`ViewPort.json`](src/config/UI/EditorMode/ViewPort.json) — Viewport window and its layout attachment.
- [`Toolbar.json`](src/config/UI/EditorMode/Toolbar.json) — SidePanel window and its layout attachment.
- [`FileButtonPopUpMenu.json`](src/config/UI/EditorMode/FileButtonPopUpMenu.json) — popup configuration and its State binding.

## Current boundaries

- `DataManager` owns the managers; elements refer to States only by JSON Pointer paths.
- `UIButton` stores action paths; `UILogic` executes them. `UIRenderer` only reports the click.
- `UIPopUp` uses an `open.bind` path. The renderer opens the ImGui popup when `UILogic` reports it requested, and calls `ClosePopup` when ImGui closes it.
- Layout attachment uses element names to find targets; parent-child ownership is represented by `parentID`.

## Known limitations

- `ConfigManager` keeps configs in an `unordered_map` by type, so the order in which types (`List`, `States`, `UI`) are loaded is not guaranteed. Only the order of files inside one type follows `ConfigList.json`.
- A missing autoload config file throws from `ConfigLoader::Load`, and nothing catches it during `DataManager::Initialize()`.
- Elements are stored in an `unordered_map` by name, so window draw order is unspecified, and each window scans all elements to find its children.
- `UIElementFactory` selects the element type with an `if` chain, and only buttons use the `parentId` argument.
- Popups are created and opened, but have no content yet.
- `IDManager` terminates the application on critical config errors (non-integer ID, or a block with neither ID nor name).
