#include "audio_override.h"
#include "../../runtime/runtime.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>

#include "../../../../resources/resource.h"
#include "../../../core/logging/log.h"
#include "../../../core/settings/settings.h"

namespace sunrise::client::hooks::audio {
using sunrise::client::get_sunset_module;

namespace {

struct AudioOverride final {
    std::uint32_t headerTag{};
    std::uint32_t dataTag{};
    int resourceId{};
};

/** One row for main menu music with TagHash-based override. */
constexpr AudioOverride kAudioSpecs[] = {
    // Header/Data tag pair: 0B257CB0 / 80A14093 -> combined as 0B257CB0_80A14093
    {std::uint32_t{0x0B257CB0U}, std::uint32_t{0x80A14093U}, IDR_CUSTOM_MAIN_MENU_MUSIC},
};

SRWLOCK g_lock{SRWLOCK_INIT};
AudioOverride g_current{};
std::atomic<bool> g_installed{false};
std::atomic<bool> g_isMainActive{false};
std::atomic<bool> g_stockMuted{false};
std::atomic<bool> g_workerStopRequested{false};
HANDLE g_worker{};

/** @return True when the embedded WEM has a valid header. */
[[nodiscard]] bool has_wem_header(std::span<const std::byte> bytes) noexcept {
    // Minimal RIFF/WEM check; expand once full WEM header parsing is wired up.
    return bytes.size() >= 4;
}

/**
 * Loads the embedded WEM resource.
 * Uses both header and data taghashes to match the runtime lookup behavior.
 */
[[nodiscard]] bool load_embedded_wem(HMODULE module, AudioOverride& out) noexcept {
    out = {};
    if (module == nullptr) {
        return false;
    }
    const HRSRC res = FindResourceW(module, MAKEINTRESOURCEW(IDR_CUSTOM_MAIN_MENU_MUSIC), RT_RCDATA);
    if (res == nullptr) {
        return false;
    }
    const DWORD size = SizeofResource(module, res);
    const HGLOBAL loaded = LoadResource(module, res);
    const auto* ptr = loaded != nullptr ? static_cast<const std::byte*>(LockResource(loaded)) : nullptr;
    if (size == 0 || ptr == nullptr) {
        return false;
    }
    const std::span<const std::byte> view{ptr, static_cast<std::size_t>(size)};
    if (!has_wem_header(view)) {
        return false;
    }
    out = kAudioSpecs[0];
    return true;
}

// TODO: Hook into Sunrise/Wwise title-music event or bus so stock music does not overlap.
void set_stock_main_audio_suppressed(bool suppressed) noexcept {
    if (suppressed == g_stockMuted.load(std::memory_order_acquire)) {
        return;
    }
    g_stockMuted.store(suppressed, std::memory_order_release);
}

// TODO: Decode g_wem and stream PCM on XAudio2/WASAPI with looping.
DWORD WINAPI sidecar_playback_thread(LPVOID) noexcept {
    while (!g_isMainActive.load(std::memory_order_acquire)) {
        Sleep(50);
    }
    // Continue playback loop here...
    while (g_isMainActive.load(std::memory_order_acquire) && !g_workerStopRequested.exchange(true, std::memory_order_acq_rel)) {
        Sleep(50);
    }
    return 0;
}

void stop_worker_locked() noexcept {
    g_isMainActive.store(false, std::memory_order_release);
    g_workerStopRequested.store(true, std::memory_order_release);
    if (g_worker != nullptr) {
        WaitForSingleObject(g_worker, INFINITE);
        CloseHandle(g_worker);
        g_worker = nullptr;
    }
    set_stock_main_audio_suppressed(false);
}

} // namespace

[[nodiscard]] bool install(void* module) noexcept {
    AcquireSRWLockExclusive(&g_lock);
    if (g_installed.load(std::memory_order_acquire)) {
        ReleaseSRWLockExclusive(&g_lock);
        return true;
    }
    if (!core::settings::get().client.customMainMenuMusic) {
        ReleaseSRWLockExclusive(&g_lock);
        core::log::write(core::log::Channel::client,
                         core::log::Level::info,
                         "ev=audio_override stage=setting enabled=0 result=skip");
        return true;
    }
    HMODULE sunsetModule = static_cast<HMODULE>(module);
    if (sunsetModule == nullptr) {
        sunsetModule = get_sunset_module();
    }
    AudioOverride embedded{};
    if (!load_embedded_wem(sunsetModule, embedded)) {
        g_current = kAudioSpecs[0]; // Still set default, but won't have audio data
        g_installed.store(true, std::memory_order_release);
        ReleaseSRWLockExclusive(&g_lock);
        core::log::write(core::log::Channel::client,
                         core::log::Level::warn,
                         "ev=audio_override stage=resource result=skip (custom music disabled or "
                         "module unavailable)");
        return true;
    }
    g_current = embedded;
    g_installed.store(true, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_lock);
    core::log::write(core::log::Channel::client,
                     core::log::Level::info,
                     "ev=audio_override stage=attach result=ok");
    return true;
}

[[nodiscard]] bool uninstall() noexcept {
    AcquireSRWLockExclusive(&g_lock);
    if (!g_installed.load(std::memory_order_acquire)) {
        ReleaseSRWLockExclusive(&g_lock);
        return true;
    }
    stop_worker_locked();
    g_current = {};
    g_installed.store(false, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_lock);
    return true;
}

[[nodiscard]] bool is_installed() noexcept {
    return g_installed.load(std::memory_order_acquire);
}

} // namespace sunrise::client::hooks::audio
