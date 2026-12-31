# Kold Admin Panel

A clean, modern **draggable** & **hideable** admin panel for Geometry Dash (Geode).

**Targets:** Geode **6.0.0+** · Geometry Dash **2.2091**

---

## Download / Install

### [Download latest release (Android)](https://github.com/WhatsThatCyan/Kold/releases/latest)

Direct release page: **https://github.com/WhatsThatCyan/Kold/releases/tag/v1.0.0-android**

1. Open the release page (must be logged into GitHub if the repo is private)
2. Under **Assets**, click **`whatsthatcyan.kold.geode`**
3. Install into Geometry Dash with Geode:
   - Drag the `.geode` onto the game window, **or**
   - Put it in your Geode **mods** folder
4. Open the **Geode** menu → enable **Kold Admin Panel**

**Android / Chromebook:** use the Android release asset.  
**Windows:** build from Actions or ask for a Windows release asset.

---

## Features

- Fully **draggable** panel (drag from the title bar)
- **Hide** the panel → floating **K** button appears (also draggable)
- Click the K button to reopen the panel
- Cyan button on the main menu bottom bar

### Tools

| Category | Features |
|----------|----------|
| **Player** | Noclip, Speedhack (1.5x), Show Hitboxes |
| **Level** | Copy Level ID, Restart Level |
| **Visual** | Live FPS counter |
| **Misc** | Open Geode Mods list |

### Working Features
- ✅ **Noclip** — hooks `PlayLayer::destroyPlayer`
- ✅ **Speedhack** — multiplies delta time via `CCScheduler`
- ✅ **Hitboxes** — draws player collision boxes
- ✅ **FPS Counter** — live overlay in the top-right

## Controls

| Action | How |
|--------|-----|
| Open / Close panel | Cyan button on main menu bottom bar |
| Hide panel | Click **Hide** |
| Show again | Click the floating **K** button |
| Move panel | Drag the title bar |
| Move K button | Drag the K button |

## Building from source

1. Install [Geode CLI](https://docs.geode-sdk.org/getting-started/geode-cli/)
2. Point `GEODE_SDK` at a Geode 6 SDK
3. Run:

```bash
geode build
```

Or use **GitHub Actions** on this repo (Android build + release).

## License

MIT
