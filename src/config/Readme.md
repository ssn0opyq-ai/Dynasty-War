
# Dynasty War  Configuration Documentation

Dynasty War uses JSON configuration files to define application settings and UI elements.

# Configuration System

## ConfigList.json

`ConfigList.json` is the main configuration registry of the application.

**This file is critical and must be present for the configuration system to work.**

It contains references to other configuration files, including their names, types, paths and autoload settings.

### Configuration Properties

| Property | Description |
|---|---|
| `name` | Configuration name |
| `type` | Configuration category |
| `path` | Path to the configuration file |
| `autoload` | Determines whether the configuration is loaded automatically |

### Example

```json
{
  "configs": [
    {
      "name": "UI",
      "path": "config/UIElementsList.json",
      "autoload": true
    },
    {
      "type": "UI",
      "name": "TopPanel",
      "path": "config/UI/EditorMode/TopPanel.json",
      "autoload": true
    },
    {
      "type": "UI",
      "name": "Viewport",
      "path": "config/UI/EditorMode/Viewport.json",
      "autoload": true
    },
    {
      "type": "UI",
      "name": "ToolBar",
      "path": "config/UI/EditorMode/Toolbar.json",
      "autoload": true
    }
  ]
}
```

### Configuration Loading Order

Configuration entries are processed in the order in which they appear in `ConfigList.json`.

Loading order is important when configurations reference other elements.

For example, a window attached to another window requires the target window to exist before the layout is resolved.

### Optional Configuration Files

All configuration files other than `ConfigList.json` are optional.

They can be removed without causing the application to crash. However, the corresponding UI elements or features will not be available.

---

## UIElementsList.json

Defines the UI element types supported by the configuration system.

### Example

```json
[
  "window",
  "button"
]
```

Each entry represents a supported UI element type.

---

## UI Element Configuration

Individual UI elements are described in separate JSON files.

The root JSON key defines the element type, and its value contains an array of elements of that type.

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

Supported attachment sides:

- `Right`
- `Left`
- `Top`
- `Bottom`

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
