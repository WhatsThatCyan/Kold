# Kold Admin Panel

A clean, modern **draggable** & **hideable** admin panel for Geometry Dash (Geode).

**Targets:** Geode **v6.0.0+** · Geometry Dash **2.2091**

## Features

- Fully **draggable** panel (drag from the title bar)
- **Hide** the panel → floating **K** button appears (also draggable)
- Click the K button to reopen the panel
- Hotkeys: **F8** or **K**
- Button on the main menu bottom bar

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

## Building

1. Install [Geode CLI](https://docs.geode-sdk.org/getting-started/install)
2. Make sure `GEODE_SDK` points to a **Geode v6** SDK
3. Run:

```bash
geode build
```

The `.geode` file will be in the build output. Drag it into Geometry Dash (with Geode installed) or put it in your mods folder.

## Controls

| Action | How |
|--------|-----|
| Open / Close panel | **F8** or **K**, or cyan button on main menu |
| Hide panel | Click **Hide** |
| Show again | Click the floating **K** button |
| Move panel | Drag the title bar |
| Move K button | Drag the K button |

## License

MIT
