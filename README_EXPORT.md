# Game Export Guide

## Building for Development (With Editor)

Default build includes the editor for development:

```bash
cmake --build build
```

Then run: `build\bin\Game.exe`

## Building for Distribution (Export)

To create a standalone game without the editor:

### Option 1: Using the Export Script (Recommended)
```bash
export.bat
```

This will:
- Create a `build_export` folder
- Build in Release mode
- Disable the editor UI
- Copy all assets
- Output to `build_export\bin\`

### Option 2: Manual CMake Configuration
```bash
mkdir build_export
cd build_export
cmake .. -G Ninja -DCMAKE_BUILD_TYPE=Release -DENGINE_ENABLE_EDITOR=OFF
cmake --build . --config Release
```

## Distribution

After export, distribute the entire `build_export\bin\` folder which contains:
- `Game.exe` - The standalone game executable
- `assets/` - All game assets
- Required DLL files (if any)

## Build Options

- `ENGINE_ENABLE_EDITOR` - ON/OFF - Includes editor UI (default: ON)
- `ENGINE_BUILD_EXAMPLES` - ON/OFF - Build the example game (default: ON)
- `CMAKE_BUILD_TYPE` - Debug/Release - Build configuration

## Differences Between Development and Export Builds

### Development Build (Editor Enabled)
- Full editor UI with Hierarchy, Inspector, Console
- Play/Stop buttons to test gameplay
- Create/Edit/Delete entities
- WASD controls only work in Play mode
- Larger executable size

### Export Build (Editor Disabled)
- No editor UI - clean game view
- WASD controls always enabled
- Starts directly in play mode
- Smaller executable size
- Optimized for performance (Release mode)

## Tips

1. Always test your export build before distribution
2. Use Release mode for exports (better performance)
3. Keep Development builds for testing and iteration
4. The export build automatically enables gameplay controls
