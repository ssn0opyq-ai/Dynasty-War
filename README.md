# Dynasty War — Configuration Documentation

Dynasty War uses JSON configuration files to define application settings and UI elements.

# Configuration System

## ConfigList.json

`ConfigList.json` is the main configuration registry of the application.

**This file is critical and must be present for the configuration system to work.**

It contains references to other configuration files, including their types, paths and autoload settings.

### Configuration Properties

| Property | Description |
|---|---|
| `type` | Configuration category (required). Currently used: `List`, `States`, `UI` |
| `path` | Path to the configuration file (required) |
| `autoload` | Determines whether the configuration is loaded automatically (default: `false`) |
| `name` | Optional human-readable label. It is not read by the application yet |

Entries without `type` or `path` are ignored.

### Example

```json
{
  "configs": [
    {
      "type": "List",
      "path": "config/UIElementsList.json",
      "autoload": true
    },
    {
      "type": "States",
      "path": "config/States.json",
      "autoload": true
    },
    {
      "type": "UI",
      "path": "config/UI/EditorMode/TopPanel.json",
      "autoload": true
    },
    {
      "type": "UI",
      "path": "config/UI/EditorMode/ViewPort.json",
      "autoload": true
    }
  ]
}
```

### Configuration Types

| Type | Purpose |
|---|---|
| `List` | Registers the names of UI blocks (see `UIElementsList.json`) |
| `States` | Initial State data |
| `UI` | UI element descriptions (windows, widgets, popups) |

### Configuration Loading Order

Configurations are grouped by `type`. Inside one type, files are processed in the order in which they appear in `ConfigList.json`.

The order between different types is currently **not guaranteed**. `UI` configs rely on the block names registered by the `List` config, so keep this in mind when adding new types.

### Missing Configuration Files

Set `autoload` to `false` (or remove the entry) to disable a configuration.

Currently a file listed with `autoload: true` that cannot be found causes a loading error, and the application does not start. File paths are case-sensitive on some systems, so keep the names in `ConfigList.json` identical to the real file names.

---

## UIElementsList.json

Defines the names of the UI blocks that the configuration system processes. It is loaded as a configuration of the `List` type.

### Example

```json
[
  "window",
  "widget",
  "popUp"
]
```

Each entry is a block name. For every listed block, element IDs are validated and assigned when the UI configs are loaded. `window` and `popUp` blocks are turned into UI elements; `widget` blocks are searched inside windows.

---

## States.json

Defines the initial State data. Elements refer to States by JSON Pointer paths, for example `/states/editor_mode/top_panel/filePopUpMenu`.

```json
{
  "states": {
    "editor_mode": {
      "top_panel": {
        "filePopUpMenu": false
      }
    }
  }
}
```

---

## UI Element Configuration

Individual UI elements are described in separate JSON files.

The root JSON key defines the element type, and its value contains an array of elements of that type.

### Element IDs

Every element can have an integer `id`.

- If `id` is missing, a unique one is assigned automatically (the element must then have a `name`).
- Negative IDs are replaced with a unique ID.
- Duplicate IDs are shifted to the next free value.

Element `name` values must be unique across all loaded UI configs. A duplicate name is an error.

### Window Configuration Example

`TopPanel.json`

```json
{
  "window": [
    {
      "name": "TopPanel",
      "open": true,
      "position": {
        "x": 0,
        "y": 0
      },
      "size": {
        "x": 1280,
        "y": 40
      },
      "flags": [
        "NoMove",
        "NoResize",
        "NoCollapse",
        "NoTitleBar"
      ],
      "color": {
        "r": 40,
        "g": 40,
        "b": 40,
        "a": 0
      }
    }
  ]
}
```

### Window Layout Example

Windows can be attached to other windows using the `layout` property.

`SidePanel.json`

```json
{
  "window": [
    {
      "name": "SidePanel",
      "open": true,
      "layout": {
        "attach": "Viewport",
        "side": "Right"
      },
      "size": {
        "x": 280,
        "y": 680
      },
      "flags": [
        "NoMove",
        "NoResize",
        "NoCollapse",
        "NoTitleBar"
      ],
      "color": {
        "r": 40,
        "g": 40,
        "b": 40,
        "a": 0
      }
    }
  ]
}
```

| Layout Property | Description |
|---|---|
| `attach` | Name of the target window |
| `side` | Side on which the window is attached |
| `padding` | Optional offsets: `left`, `right`, `top`, `bottom` |

Supported attachment sides:

- `Right`
- `Left`
- `Top`
- `Bottom`

Attachments are resolved by element name every frame. Chains of attachments (a window attached to a window that is itself attached to another) are currently resolved in no guaranteed order.

### Widgets

Widgets are described in a `widget` array inside a window. Each widget needs a `type`; widgets without a `type` are skipped. The widget's parent is the window that contains it.

Supported widget types: `button`.

`TopPanel.json` (fragment)

```json
{
  "window": [
    {
      "name": "TopPanel",
      "id": 0,
      "widget": [
        {
          "type": "button",
          "id": 10,
          "name": "File",
          "position": { "x": 10, "y": 10 },
          "visible": true,
          "action": [
            "/states/editor_mode/top_panel/filePopUpMenu"
          ]
        }
      ]
    }
  ]
}
```

| Button Property | Description |
|---|---|
| `type` | Must be `button` |
| `name` | Button label; also its unique element name |
| `position` | Position inside the parent window |
| `visible` | Hides the button when `false` |
| `action` | Array of State paths. Each press toggles the boolean State at every path |

An `active` property can be written in the config, but it is not read yet.

### Popups

Popups are described in a `popUp` array. The popup is shown while the State at `open.bind` is `true`, and the State is set back to `false` when the popup closes.

`FileButtonPopUpMenu.json`

```json
{
  "popUp": [
    {
      "name": "FilePopUpMenu",
      "position": {
        "x": 20,
        "y": 20
      },
      "open": {
        "bind": "/states/editor_mode/top_panel/filePopUpMenu"
      }
    }
  ]
}
```

`bind` must be a JSON Pointer that starts with `/` and points to a boolean State.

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
