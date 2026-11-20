# Kold Admin Panel

A clean, modern **draggable** & **hideable** admin panel for Geometry Dash (Geode).

## Features

- Fully **draggable** panel (drag from the title bar)
- **Hide** the panel → a small floating **K** button appears (also draggable)
- Click the K button to reopen the panel
- Hotkeys: **F8** or **K** to toggle the panel
- Button on the main menu bottom bar

### Tools

| Category | Features |
|----------|----------|
| **Player** | Noclip, Speedhack (1.5x), Show Hitboxes |
| **Level** | Copy Level ID, Restart Level |
| **Visual** | Real-time FPS counter |
| **Misc** | Open Geode Mods list |

### Working Features
- ✅ **Noclip** — hooks `PlayLayer::destroyPlayer`
- ✅ **Speedhack** — multiplies delta time via `CCScheduler`
- ✅ **Hitboxes** — draws player collision boxes
- ✅ **FPS Counter** — live overlay in the top-right

## Building

```bash
geode build
```

Make sure you have the Geode SDK and CLI set up.

## Controls

| Action | How |
|--------|-----|
| Open / Close panel | F8 or K key, or the cyan button on main menu |
| Hide panel | Click "Hide" on the panel |
| Show again | Click the floating **K** button |
| Move panel | Drag the title bar |
| Move K button | Drag the K button |

## License

MIT