#include "internal.h"

namespace sunrise::client {

HMODULE g_sunsetModule{};

void init_sunset_module(void* module) noexcept {
    HMODULE handle = nullptr;
    if (module != nullptr) {
        handle = static_cast<HMODULE>(module);
    } else {
        // For self-hooking scenario, get our own module handle
        handle = GetModuleHandleW(nullptr);
    }
    g_sunsetModule = handle;
}

HMODULE get_sunset_module() noexcept {
    return g_sunsetModule;
}

} // namespace sunrise::client
