# Architecture

This document describes the **current implementation**, not planned features.

## Overview

The application loads UI, State and bind configuration from JSON, builds a tree of UI elements, resolves their layout and draws them through ImGui. Everything the user can do (a key, a button, the console) is a **command line**; commands are executed in one place, once per frame.

```text
JSON files
    |
    v
ConfigLoader --> DataManager (facade)
                    |
     +-------+------+-------+--------------+-------------+
     |       |              |              |             |
ConfigManager IDManager StateManager  UIDataManager  BindManager
(config map)  (unique   (States)      (UI configs    (key binds)
              IDs)                    + block names)

Application (owns everything, runs the frame loop)
    |
    +-- UI -------- UIElementFactory -- UIElementParser
    |    |  \
    |    |   UIElementIndex (by ID / by name)
    |    +-- UILayoutManager      (positions)
    |    +-- UIRenderer --> UILogic
    |
    +-- InputManager -- BindEvaluator ----------+
    |                                           |
    +-- UI buttons / console input -------------+--> CommandQueue
                                                          |
                                                          v
    CommandExecutor --> CommandRegistry <-- APIs (Core, Data, UI)
          ^
          +-- Query(): read-only commands for texts bound to data

spdlog --> ConsoleSink --> ConsoleBuffer --> console.get.out --> UIText
```

## Frame

[`Application::Run`](src/application/Application.cpp) runs these stages in order:

1. Events: ImGui and `InputManager` receive every event.
2. Binds: `BindEvaluator` is asked once per frame; actions of the triggered binds go to the `CommandQueue` (skipped while a text field has the keyboard).
3. Layout: `UILayoutManager::Resolve`.
4. Drawing: `UIRenderer::DrawAll`. Button clicks and Enter in an input only push lines to the queue.
5. Commands: `CommandExecutor::ProcessQueue` runs everything queued (commands queued by commands wait for the next frame).
6. Render.

## Startup

1. [`main.cpp`](src/main.cpp) creates `Application` and calls `Initialize()` and `Run()`.
2. `Application` installs the `ConsoleSink` into spdlog, so even the start-up log reaches the console.
3. `DataManager::Initialize()` loads the configs in a fixed order by type: `List`, `States`, `UI`, `Binds`, others. For `UI` configs it first assigns IDs (`IDManager::CheckIDs`).
4. `UI::Load()` builds the elements (see below) and resolves `attach` references to IDs.
5. The APIs register their commands in the `CommandRegistry`.

## Data and configuration (`src/core`)

- [`DataManager`](src/core/DataManager.h) — facade over the managers below; runs the loading sequence.
- [`ConfigManager`](src/core/ConfigManager.h) — config map from `ConfigList.json`.
- [`IDManager`](src/core/IDManager.h) — keeps IDs unique and assigns missing ones.
- [`StateManager`](src/core/StateManager.h) — State data addressed by JSON Pointer paths.
- [`ConfigNavigator`](src/core/ConfigNavigator.h) — recursive JSON search used by `IDManager`.
- [`ConfigLoader`](src/ConfigLoader.h) — JSON file loading.
- [`ConsoleBuffer`](src/core/ConsoleBuffer.h) — the last lines of the console output (thread safe).
- [`ConsoleSink`](src/core/ConsoleSink.h) — spdlog sink that copies every log line into the `ConsoleBuffer`.

## Input (`src/core/input`)

- [`InputManager`](src/core/input/InputManager.h) — key state per frame: held, went down, went up.
- [`BindManager`](src/core/input/BindManager.h) — binds loaded from `Binds.json`: keys, trigger, action (command lines).
- [`BindEvaluator`](src/core/input/BindEvaluator.h) — decides whether a bind fired this frame. Triggers `press`, `hold`, `release` (alias `click`), combinable with `+`.

## UI (`src/ui`)

- [`UI`](src/ui/UI.h) — builds and owns the elements. Elements are kept in loading order.
- [`UIElementIndex`](src/ui/UIElementIndex.h) — lookup by **ID** (O(1), used every frame) and by name (only for configs and commands). Names do not have to be unique; IDs must be.
- [`UIElementFactory`](src/ui/UIElementFactory.h) / [`UIElementParser`](src/ui/UIElementParser.h) — create an element by type and apply its JSON properties.
- [`UILayoutManager`](src/ui/UILayoutManager.h) — attached elements follow their target (by ID), anchored elements fill their parent.
- [`UIRenderer`](src/ui/UIRenderer.h) — draws windows, child windows, popups, buttons, inputs and texts. Windows and popups get an ImGui label `name##id`, so equal names never merge.
- [`UILogic`](src/ui/UILogic.h) — everything the UI does to data: button actions and input text go to the command queue, bound texts run read-only queries, open states are read and written through State binds.

Elements ([`src/ui/elements`](src/ui/elements)): `UIWindow`, `UIButton`, `UIPopUp`, `UIInput`, `UIText`.

### UI loading

The root of a config file is a node whose children are the blocks listed in `UIElementsList.json`. `UI::LoadNode` creates an element (the block name is the type, except `widget`, where the type is the `type` field), then loads its children recursively. The `parentID` of a child is the ID of the element that contains it.

Every element needs a valid, unique ID (assigned before loading). A reference such as `attach` is written as a name or an ID and is turned into an ID once, after everything is loaded; a bad reference is reported and that element is simply not positioned.

## Commands (`src/command system`)

- [`CommandRegistry`](src/command%20system/CommandRegistry.h) — name → handler with description and usage. A command is either a plain command or a **query** (read-only).
- [`CommandQueue`](src/command%20system/CommandQueue.h) — command lines waiting for execution.
- [`CommandExecutor`](src/command%20system/CommandExecutor.h):
  - `Execute(line)` runs a line (`name arg1 "arg 2"`); a line starting with `/` is a shortcut for `state.toggle <path>`.
  - `Query(line)` runs a line only if it is a query, does not log; `/path` is a shortcut for `state.value <path>`.
  - `ProcessQueue()` runs the queue once per frame and logs every command and its result.
- [`APIWrapper`](src/command%20system/api/APIWrapper.h) — a group of commands. An API does not execute anything; at startup it registers its commands. Modules:
  - `CoreAPI`: `help`, `list`, `echo`, `console`, `console.submit`, `console.clear`, `console.get.out`, `close`.
  - `DataAPI`: `state.get`, `state.value`, `state.set`, `state.toggle`.
  - `UIAPI`: `ui.list`, `ui.open`, `ui.close`, `ui.toggle`.

Queries: `help`, `list`, `echo`, `console.get.out`, `state.get`, `state.value`, `ui.list`.

[`ApplicationContext`](src/application/ApplicationContext.h) is a struct of references (window, data, UI, UI logic, command queue, console buffer) that the APIs receive.

## Console

```text
spdlog -> ConsoleSink -> ConsoleBuffer
                              |
          console.get.out (query) -> UIText "bind" -> window
typed text + Enter / Send -> UILogic::SubmitInput -> CommandQueue -> CommandExecutor
```

The console window is described in [`ConsoleWindow.json`](src/config/UI/app/ConsoleWindow.json): an output text bound to `console.get.out`, an input with `submitOnEnter`, and a Send button with the action `console.submit`. The commands you type are logged by the executor together with their results, so they appear in the output through the sink.

## Boundaries

- Sources of commands (binds, buttons, console input) know nothing about the APIs; APIs know nothing about the sources.
- A `UIText` can only run queries, so a bound text can never change anything.
- The renderer never touches data directly: it talks to `UILogic`.
- Elements refer to States by JSON Pointer paths and to each other by ID.

## Known limitations

- `CoreAPI` knows the State `/states/app/console` and the default input name `consoleInput`.
- `DataManager.h` includes `ui/UIDataManager.h`, so the core depends on the UI.
- `IDManager` terminates the application on critical config errors.
- A bound text polls its commands (every 0.1 s by default, see `refresh`).
- `UIText` draws all its lines every frame, there is no clipping for long texts.
- Binds are disabled while a text field has the keyboard, so a key bind cannot close the console while you type in it.
- Child windows ignore their own `open` state; they are drawn whenever the parent is.
