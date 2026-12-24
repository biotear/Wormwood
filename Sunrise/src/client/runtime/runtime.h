#pragma once

#include <Windows.h>

namespace sunrise::client {

/**
 * Initializes the Sunset (Sunrise) module handle for audio override support.
 */
void init_sunset_module(void* module) noexcept;

/**
 * Gets the loaded Sunset (Sunrise) DLL module handle.
 * @return The loaded Sunrise DLL module handle, or nullptr.
 */
[[nodiscard]] HMODULE get_sunset_module() noexcept;

namespace runtime {

/**
 * Initializes Client-owned process state without installing hooks.
 * @param module Loaded DLL module used for module-relative Client configuration.
 */
[[nodiscard]] bool initialize(void* module) noexcept;

/** Resolves main-image targets and installs the game hooks once. */
[[nodiscard]] bool activate_main_once() noexcept;

/** Installs the presentation hooks once, independently of the game image sweep. */
[[nodiscard]] bool activate_graphics_once() noexcept;

/**
 * Resolves targets in one loaded Steam networking image and installs its hook group once.
 * @param networkingModule Exact loaded steamnetworkingsockets module.
 * @return True when the platform stage is active or was already active.
 */
[[nodiscard]] bool activate_platform_once(HMODULE networkingModule) noexcept;

/** Removes Client hooks and clears resolved process targets. */
[[nodiscard]] bool shutdown() noexcept;

} // namespace runtime

} // namespace sunrise::client
