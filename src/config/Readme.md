# Dynasty War — Configuration Documentation

Dynasty War uses JSON configuration files to define application settings, States, key binds and UI elements.

# Configuration System

## ConfigList.json

`ConfigList.json` is the main configuration registry of the application.

**This file is critical and must be present for the configuration system to work.**

It contains references to other configuration files, including their types, paths and autoload settings.

### Configuration Properties

| Property | Description |
|---|---|
| `type` | Configuration category (required): `List`, `States`, `UI`, `Binds` |
| `path` | Path to the configuration file (required) |
| `autoload` | Determines whether the configuration is loaded automatically (default: `false`) |
| `name` | Optional label, not read by the application |

Entries without `type` or `path` are ignored.

### Example

```json
{
  "configs": [
    { "type": "List",   "path": "config/UIElementsList.json", "autoload": true },
    { "type": "States", "path": "config/States.json",         "autoload": true },
    { "type": "UI",     "path": "config/UI/EditorMode/TopPanel.json", "autoload": true },
    { "type": "UI",     "path": "config/UI/app/ConsoleWindow.json",   "autoload": true },
    { "type": "Binds",  "path": "config/Binds.json",          "autoload": true }
  ]
}
```

### Configuration Loading Order

Types are loaded in a fixed order: `List`, `States`, `UI`, `Binds`, then any other type. Files of the same type are loaded in the order of `ConfigList.json`.

### Missing Configuration Files

Set `autoload` to `false` (or remove the entry) to disable a configuration. A file listed with `autoload: true` that cannot be found is an error: the application reports it and does not start. File names are case-sensitive on some systems, so keep them identical to the real names.

---

## UIElementsList.json

Defines the names of the UI blocks that are processed when the UI is loaded. It is a configuration of the `List` type.

```json
[
  "window",
  "widget",
  "popUp"
]
```

For every listed block, element IDs are assigned, and the block is searched for in the UI configs. `window` and `popUp` are top-level blocks; `widget` is a slot inside a window or popup whose `type` field says what it really is.

---

## States.json

Initial State data. Elements refer to States by JSON Pointer paths.

```json
{
  "states": {
    "app": {
      "console": false,
      "editor_mode": {
        "top_panel": { "filePopUpMenu": false }
      }
    }
  }
}
```

---

## Binds.json

Key binds. Every category is an array of binds.

```json
{
  "console": [
    {
      "key": [ 54 ],
      "trigger": "press",
      "action": [ "console" ]
    }
  ]
}
```

| Property | Description |
|---|---|
| `key` | Array of SFML key codes. Several keys form a chord (all must be involved). `54` is `~`, `58` is Enter |
| `trigger` | When the bind fires (see below). Default `press` |
| `action` | Array of command lines (see [Commands](#commands)) |

### Triggers

| Trigger | Fires |
|---|---|
| `press` | At the moment the key goes down, once |
| `hold` | Every frame while the key is held |
| `release` | At the moment the key goes up (press + hold + release is a full click) |
| `click` | Same as `release` |

Triggers can be combined with `+`, in any order: `"press + release"`. If several match in one frame the action still runs once.

Binds are not evaluated while a text field has the keyboard.

---

## Element IDs and names

Every element can have an integer `id`.

- If `id` is missing, a unique one is assigned automatically.
- Negative IDs are replaced, duplicate IDs are shifted to the next free value.

Names are for people. They do not have to be unique, but a name that is used by several elements cannot be used as a reference (use the ID, which you then write in the config explicitly). A name made only of digits is read as an ID.

At runtime everything works with IDs.

---

## UI Element Configuration

Individual UI elements are described in separate JSON files. The root JSON key defines the block type, and its value is an array of elements.

### Window

```json
{
  "window": [
    {
      "name": "TopPanel",
      "open": true,
      "position": { "x": 0, "y": 0 },
      "size": { "x": 1280, "y": 40 },
      "flags": [ "NoMove", "NoResize", "NoCollapse", "NoTitleBar" ],
      "color": { "r": 40, "g": 40, "b": 40, "a": 0 }
    }
  ]
}
```

`open` is a boolean, or an object with a State that holds the open state:

```json
"open": { "bind": "/states/app/console" }
```

The close button (X) of a bound window writes the State back.

### Layout

An element can be attached to another one:

```json
"layout": {
  "attach": "Viewport",
  "side": "Right",
  "padding": { "left": 0, "top": 0 }
}
```

| Property | Description |
|---|---|
| `attach` | A name or an ID of the target (an ID is a number). It is turned into an ID once, after loading |
| `side` | `Right`, `Left`, `Top`, `Bottom` |
| `padding` | Optional offsets: `left`, `right`, `top`, `bottom` |

Or anchored to its parent:

```json
"layout": { "anchor": "parent", "top": 10, "left": 10, "right": 20, "bottom": 50 }
```

`left` and `top` set the position inside the parent, `right` and `bottom` the distance to its edges (the size follows), `width` and `height` set a fixed size.

Attachments are resolved every frame. Chains of attachments work in any order.

### Widgets and child windows

Widgets are described in a `widget` array inside a window or popup. Each widget needs a `type`; widgets without a `type` are skipped. The parent of a widget is the element that contains it. Widgets can be nested: a widget of type `window` is a child window inside its parent and can have its own `widget` array.

Supported types: `button`, `input`, `text`, `window` (child window).

### Button

```json
{
  "type": "button",
  "name": "File",
  "position": { "x": 10, "y": 10 },
  "visible": true,
  "action": [ "/states/app/editor_mode/top_panel/filePopUpMenu" ]
}
```

| Property | Description |
|---|---|
| `name` | The label of the button |
| `position` | Position inside the parent |
| `visible` | Hides the button when `false` |
| `action` | Array of command lines, queued on click. A line that starts with `/` is a State path and toggles it |

An `active` property can be written, but it is not read yet.

### Input

```json
{
  "type": "input",
  "name": "consoleInput",
  "position": { "x": 5, "y": 5 },
  "submitOnEnter": true
}
```

| Property | Description |
|---|---|
| `size.x` | Width of the field. Without it the field fills the window |
| `submitOnEnter` | Enter sends the typed text as a command line and clears the field |

### Text

```json
{
  "type": "text",
  "name": "consoleOutputText",
  "color": { "r": 0, "g": 200, "b": 0, "a": 255 },
  "autoscroll": true,
  "refresh": 0.1,
  "bind": [ "console.get.out" ]
}
```

| Property | Description |
|---|---|
| `text` | Static text: a string (`\n` starts a new line) or an array of lines |
| `bind` | Array of commands whose output is the text. Only read-only commands (queries) are allowed, so a text can never change anything. A line that starts with `/` shows the value of that State |
| `refresh` | Seconds between two updates of a bound text. `0` = every frame. Default `0.1` |
| `color` | Text color. Alpha `0` is invisible. Without `color` the default ImGui text color is used |
| `fontSize` | Font size in pixels (not `size`, which is the size of the element) |
| `layout.horizontal` | `left`, `center`, `right` |
| `layout.vertical` | `top`, `middle`, `bottom` |
| `autoscroll` | Scroll to the last line after drawing (for logs) |
| `position` | Optional. Without it the text flows naturally inside the window |

When `bind` is set the text is replaced by the command output, so `text` is only used as long as there is no `bind`.

Examples of binds:

```json
"bind": [ "console.get.out" ]
"bind": [ "/states/app/console" ]
"bind": [ "state.value /states/app/editor_mode/is_editor_mode", "ui.list" ]
```

### PopUp

```json
{
  "popUp": [
    {
      "name": "FilePopUpMenu",
      "position": { "x": 20, "y": 20 },
      "open": { "bind": "/states/app/editor_mode/top_panel/filePopUpMenu" },
      "widget": [
        { "type": "button", "name": "Open", "position": { "x": 5, "y": 5 } }
      ]
    }
  ]
}
```

The popup is shown while the State at `open.bind` is `true`; choosing an item (clicking a button inside) closes it, and the State is set back to `false`.

---

# Commands

A command line is `name arg1 "arg with spaces"`. Binds, buttons and the console queue command lines; they run once per frame. `help` lists all commands, `help <command>` shows one.

| Command | Description |
|---|---|
| `help [command]` | Show all commands or one |
| `list` | Names of all commands |
| `echo <text...>` | Print the arguments |
| `console` | Open or close the console window |
| `console.submit [input]` | Run the text of a console input (default `consoleInput`) |
| `console.clear` | Clear the console output |
| `console.get.out [count]` | Console output, all lines or the last N |
| `close` | Close the game |
| `state.get <path>` | `path = value` |
| `state.value <path>` | Only the value (for bound texts) |
| `state.set <path> <value>` | Set a State, the type of the value must not change |
| `state.toggle <path>` | Switch a boolean State |
| `ui.list` | List UI elements: id, name, type, parent, open |
| `ui.open <id or name>` | Open a window or a popup |
| `ui.close <id or name>` | Close it |
| `ui.toggle <id or name>` | Open it, or close it if it is open |

Queries (read-only, usable in `text` binds): `help`, `list`, `echo`, `console.get.out`, `state.get`, `state.value`, `ui.list`.

Everything written to the log (including the commands you run and their results) is also shown in the console output.

---

# Supported Window Flags

Window flags control the appearance, behavior and interaction of ImGui windows.

Flags are specified as an array of strings in the window configuration.

## Standard Flags

| Flag | Description |
|---|---|
| `NoTitleBar` | Removes the window title bar. |
| `NoResize` | Disables window resizing. |
| `NoMove` | Disables dragging. |
| `NoScrollbar` | Disables scrollbars. |
| `NoScrollWithMouse` | Disables mouse wheel scrolling. |
| `NoCollapse` | Removes the collapse button. |
| `AlwaysAutoResize` | Automatically resizes the window to fit its content. |
| `NoBackground` | Removes background rendering. |
| `NoSavedSettings` | Prevents ImGui from storing window layout settings. |
| `NoMouseInputs` | Makes the window ignore mouse input. |
| `MenuBar` | Enables menu bar support. |
| `HorizontalScrollbar` | Forces horizontal scrollbar support. |
| `NoFocusOnAppearing` | Prevents the window from automatically receiving focus when appearing. |
| `NoBringToFrontOnFocus` | Prevents the window from being brought to the front when focused. |
| `AlwaysVerticalScrollbar` | Always displays the vertical scrollbar. |
| `AlwaysHorizontalScrollbar` | Always displays the horizontal scrollbar. |
| `NoNavInputs` | Disables keyboard/gamepad navigation input. |
| `NoNavFocus` | Prevents the window from receiving navigation focus. |
| `UnsavedDocument` | Marks the window as having unsaved changes. |

## Composite Flags

Composite flags combine multiple standard flags into a single configuration option.

| Flag | Equivalent Flags | Description |
|---|---|---|
| `NoNav` | `NoNavInputs` + `NoNavFocus` | Disables navigation inputs and navigation focus. |
| `NoDecoration` | `NoTitleBar` + `NoResize` + `NoScrollbar` + `NoCollapse` | Removes standard window decorations. |
| `NoInputs` | `NoMouseInputs` + `NoNavInputs` + `NoNavFocus` | Disables mouse and navigation interaction. |

### Composite Flag Example

```json
{
  "flags": [
    "NoDecoration",
    "NoInputs"
  ]
}
```

## Multiple Flags

Multiple flags can be combined in a single window configuration.

```json
{
  "flags": [
    "NoMove",
    "NoResize",
    "NoCollapse",
    "NoTitleBar"
  ]
}
```

---
