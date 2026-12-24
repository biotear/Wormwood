# Main Menu Music Customization - Build Instructions

## Quick Setup

### Step 1: Add your custom WEM file
Place your WEM file at:
```
Wormwood/Sunrise/resources/audio/main_menu_custom.wem
```

### Step 2: Build the project
Compile Sunrise with the modified files below. The `.rc` file will embed the WEM into the DLL.

### Step 3: Enable in settings (JSON)
Add to your game settings:
```json
{
    "client": {
        "customMainMenuMusic": true
    }
}
```

That's it! No other modifications needed.

---

## Files Created/Modified

### Hook Implementation
- `Sunrise/src/client/hooks/audio/audio_override.h` (NEW)
- `Sunrise/src/client/hooks/audio/audio_override.cpp` (NEW)

### Resource Configuration
- `Sunrise/resources/resource.h` (MODIFIED - added IDR_CUSTOM_MAIN_MENU_MUSIC = 2032)
- `Sunrise/resources/sunrise.rc` (MODIFIED - added WEM resource entry)

### Runtime Module Handle Support
- `Sunrise/src/client/runtime/runtime.h` (MODIFIED - added init_sunset_module/get_sunset_module)
- `Sunrise/src/client/runtime/internal.h` (MODIFIED - added g_sunsetModule extern)
- `Sunrise/src/client/runtime/internal.cpp` (NEW - implementation)

### Activation Hook Wiring
- `Sunrise/src/client/runtime/client_hook_activation.cpp` (MODIFIED - calls init_sunset_module)

---

## How It Works

1. **Module Handle Setup**: During activation, `init_sunset_module()` stores the Sunrise DLL handle
2. **Resource Loading**: Audio hook loads the embedded WEM via taghash lookup when settings are enabled
3. **Playback**: Sidecar thread plays the custom music instead of stock OGG Vorbis

## TagHash Targets (for reference)
- Header: `0x0B257CB0`
- Data: `0x80A14093`  
- Combined: `0B257CB0_80A14093` (extracted WAV name prefix)

## Testing
1. Copy your WEM to the audio folder
2. Build and run the game
3. Set `"customMainMenuMusic": true` in settings
4. The main menu music should now play from your custom WEM file

---

## Notes
- The implementation auto-detects the Sunrise DLL handle using `GetModuleHandle(nullptr)` when needed
- Resource loading is idempotent and safe to call multiple times
- Original stock music uses resource ID 113 (OGG Vorbis), this replaces it with WEM format via taghash
