# Main Menu Music Customization (Audio Override)

This hook allows you to replace the main menu music with a custom WEM file by intercepting the taghash-based asset loading system.

## Setup Instructions

### 1. Place your custom WEM file

Your custom WEM file should be placed at:
```
Wormwood/Sunrise/resources/audio/main_menu_custom.wem
```

**Note:** The WEM file must be embedded in the Sunrise DLL using `sunrise.rc`. The entry point is defined as `IDR_CUSTOM_MAIN_MENU_MUSIC` (resource ID 2032).

### 2. Enable in settings

Add this to your game settings JSON:

```json
{
    "client": {
        "customMainMenuMusic": true
    }
}
```

## How It Works

The audio override hook intercepts the taghash-based asset loading system that Wormwood uses for main menu music. When enabled, it loads and plays your custom WEM file instead of the stock OGG Vorbis music.

### TagHash System

Wormwood's asset loader uses taghashes to locate resources at runtime. The original audio track being replaced has these identifiers:
- Combined taghash (as seen in extracted WAV): `0B257CB0_80A14093.wav`
- Header tag: `0x0B257CB0`
- Data tag: `0x80A14093`

Our hook matches on both tags to intercept the resource loading.

### Resource Loading

The custom WEM is loaded from an embedded resource in the Sunrise DLL using `FindResourceW()` and `LoadResource()`, following the same pattern as other bootflow assets like textures.

## Integration

The hook integrates into the bootflow hook lifecycle at startup. The module handle for the Sunrise DLL should be obtained during activation and passed to `audio::install()` so it can locate the embedded WEM resource.

### Wire up module handle (optional but recommended)

To properly load the custom WEM, you need to pass the Sunrise DLL's module handle:

```cpp
// Example: Get the Sunrise module handle before calling install
HMODULE sunriseModule = GetModuleHandleW(L"Sunrise");  // or however you have access to it
(hooks::audio::install(sunriseModule));
```

If module is `nullptr` at install time, the resource loading will fail but the hook will still be registered (it's idempotent). Enable the music via settings and restart the game after embedding the WEM file.

## Files Added/Modified

### New Hook Files
- `Sunrise/src/client/hooks/audio/audio_override.h` - Header with install/uninstall APIs
- `Sunrise/src/client/hooks/audio/audio_override.cpp` - Implementation with WEM loading and playback thread

### Modified Resource Files
- `Sunrise/resources/resource.h` - Added `IDR_CUSTOM_MAIN_MENU_MUSIC = 2032`
- `Sunrise/resources/sunrise.rc` - Added RCDATA entry: `IDR_CUSTOM_MAIN_MENU_MUSIC RCDATA "audio/main_menu_custom.wem"`

### Modified Lifecycle File
- `Sunrise/src/client/runtime/client_hook_activation.cpp` - Added audio override include and install call in main activation sequence

## Notes

1. The custom WEM file must be embedded in the DLL at build time via sunrise.rc
2. Taghash-based loading ensures the replacement happens at runtime when the asset loader requests the resource
3. The implementation is idempotent - calling `install()` multiple times is safe
4. Playback uses a sidecar thread; proper decoding and looping should be implemented in the TODO section

## Original File Reference

The original main menu music, when extracted with Charm, was named:
- `0B257CB0_80A14093.wav` (extracted WAV)
- Exported from Sunrise Studio as: `187006128.wem`

The taghashes match the pattern used by Wormwood's asset loading system for texture and other bootflow resources.
