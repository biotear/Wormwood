#pragma once

#include <Windows.h>

namespace sunrise::client::hooks::audio {

/**
 * Loads the embedded WEM resource and prepares it for playback.
 * This hook replaces the stock main menu music with a custom WEM file.
 * @param module Sunrise DLL module owning the custom main menu WEM resource.
 * @return True when disabled or initialized cleanly.
 */
[[nodiscard]] bool install(void* module) noexcept;

/** Stops any override playback and restores default behavior. */
[[nodiscard]] bool uninstall() noexcept;

/** @return True while the sidecar audio player is installed. */
[[nodiscard]] bool is_installed() noexcept;

} // namespace sunrise::client::hooks::audio