# Architecture

This document describes the **current implementation**, not planned features.

## Overview

The framework loads UI configuration and state data from JSON, creates UI elements, resolves their layout, and renders them through ImGui.

```text
JSON files
    |
    v
ConfigLoader ---- DataManager
                     |   \\
              UI configs  States
                     |
                     v
                    UI
                     |
             UIElement collection
                     |
          +----------+-----------+
          |                      |
          v                      v
    UILayoutManager          UIRenderer
    (positions)              (ImGui + actions)
```

## Runtime flow

1. [`main.cpp`](src/main.cpp) initializes SFML and ImGui, loads UI configurations and States, creates the UI, then runs the application loop.
2. [`ConfigLoader`](src/ConfigLoader.h) reads JSON files.
3. [`DataManager`](src/core/DataManager.h) loads configuration paths, prepares UI configuration data, handles IDs, and provides access to States.
4. [`UI`](src/ui/UI.h) creates and stores UI elements from the loaded configurations.
5. [`UILayoutManager`](src/ui/UILayoutManager.h) resolves element positions using attachment targets and sides.
6. [`UIRenderer`](src/ui/UIRenderer.h) renders windows and elements through ImGui and processes button actions.

## Core components

### Data and configuration

- [`ConfigLoader.h`](src/ConfigLoader.h) / [`ConfigLoader.cpp`](src/ConfigLoader.cpp) — JSON file loading and existence checks.
- [`DataManager.h`](src/core/DataManager.h) / [`DataManager.cpp`](src/core/DataManager.cpp) — UI configuration loading, ID registration, and State access and modification.

### UI model

- [`UI.h`](src/ui/UI.h) / [`UI.cpp`](src/ui/UI.cpp) — builds the UI from JSON and owns the element collection.
- [`UIElement.h`](src/ui/UIElement.h) / [`UIElement.cpp`](src/ui/UIElement.cpp) — abstract base class containing shared element properties, including ID and parent ID.
- [`UIWindow.h`](src/ui/elements/UIWindow.h) / [`UIWindow.cpp`](src/ui/elements/UIWindow.cpp) — window element and ImGui window flags.
- [`UIButton.h`](src/ui/elements/UIButton.h) / [`UIButton.cpp`](src/ui/elements/UIButton.cpp) — button element and its State-action paths.
- [`UIPopUp.h`](src/ui/elements/UIPopUp.h) / [`UIPopUp.cpp`](src/ui/elements/UIPopUp.cpp) — popup element.

Elements are currently stored by name in `UI` as `std::unique_ptr<UIElement>`. Widgets inside a window receive the window's ID as their `parentID`.

### Layout and rendering

- [`UILayoutManager.h`](src/ui/UILayoutManager.h) / [`UILayoutManager.cpp`](src/ui/UILayoutManager.cpp) — positions attached elements relative to their target.
- [`UIRenderer.h`](src/ui/UIRenderer.h) / [`UIRenderer.cpp`](src/ui/UIRenderer.cpp) — draws windows, buttons and popups; button actions modify States through `DataManager`.
- [`ImGuiFlagParser.h`](src/parsers/ImGuiFlagParser.h) / [`ImGuiFlagParser.cpp`](src/parsers/ImGuiFlagParser.cpp) — converts configured flag names into ImGui window flags.

## Configuration files

- [`ConfigList.json`](src/config/ConfigList.json) — lists configuration files and their types.
- [`UIElementsList.json`](src/config/UIElementsList.json) — lists UI configuration sections processed by `DataManager`.
- [`States.json`](src/config/States.json) — initial State data.
- [`TopPanel.json`](src/config/UI/EditorMode/TopPanel.json) — TopPanel window and its button widget.
- [`ViewPort.json`](src/config/UI/EditorMode/ViewPort.json) — Viewport window and its layout attachment.
- [`Toolbar.json`](src/config/UI/EditorMode/Toolbar.json) — SidePanel window and its layout attachment.
- [`FileButtonPopUpMenu.json`](src/config/UI/EditorMode/FileButtonPopUpMenu.json) — popup configuration and its State binding.

## Current boundaries

- `DataManager` owns the loaded State data; elements refer to States by JSON Pointer paths.
- `UIButton` stores action paths. `UIRenderer` executes those actions.
- `UIPopUp` uses an `open.bind` path to read its open state. The renderer synchronizes ImGui popup closure back to that State.
- Layout attachment currently uses element names to find targets; parent-child widget ownership is represented by `parentID`.
