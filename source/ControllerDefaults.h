#pragma once
#ifndef NFSMW_CONTROLLERDEFAULTS_H
#define NFSMW_CONTROLLERDEFAULTS_H

#include <windows.h>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include "MemoryTools.h"
#include "ControllerSupport.h"

namespace ControllerDefaults {

    // Verified virtual addresses from IDA Pro:
    // 0x0051D702: call sub_63CD80 inside sub_51D6E0 (UIOptionsPCController Reset to Defaults callback)
    // 0x0063F976: jmp sub_63CD80 inside sub_63F850 (InitJoypad default fallback 1)
    // 0x0063F992: jmp sub_63CD80 inside sub_63F850 (InitJoypad default fallback 2)
    // 0x0063CD80: sub_63CD80 (Default GameAction joypad bindings writer)
    // 0x0091F418: GameAction array (19 entries, 52 bytes each)
    // 0x005ACD30: call sub_56E200 inside UserProfile::LoadFromBuffer (Deserialize controller bindings)
    constexpr uintptr_t ADDR_RESET_JOYPAD_BINDS_CALL = 0x0051D702;
    constexpr uintptr_t ADDR_INIT_JOYPAD_JMP1 = 0x0063F976;
    constexpr uintptr_t ADDR_INIT_JOYPAD_JMP2 = 0x0063F992;
    constexpr uintptr_t ADDR_SUB_63CD80 = 0x0063CD80;
    constexpr uintptr_t ADDR_GAME_ACTION = 0x0091F418;
    constexpr uintptr_t ADDR_PROFILE_LOAD_BINDS_CALL = 0x005ACD30;
    constexpr uintptr_t ADDR_SUB_56E200 = 0x0056E200;

    // Keep these checks aligned with the descriptors captured from
    // successful PlayStation manual rebinding.
    static_assert(ControllerPlayStation::GAMEPLAY_DEFAULTS[0].slot2.inputType == ControllerInput::INPUT_ROTATION_POSITIVE,
        "PlayStation Accelerate default must use R2 / Rotation Positive");
    static_assert(ControllerPlayStation::GAMEPLAY_DEFAULTS[0].slot2.controlIndex == 1,
        "PlayStation Accelerate default must use R2 control 1");
    static_assert(ControllerPlayStation::GAMEPLAY_DEFAULTS[1].slot2.inputType == ControllerInput::INPUT_ROTATION_POSITIVE,
        "PlayStation Brake default must use L2 / Rotation Positive");
    static_assert(ControllerPlayStation::GAMEPLAY_DEFAULTS[1].slot2.controlIndex == 0,
        "PlayStation Brake default must use L2 control 0");
    static_assert(ControllerPlayStation::GAMEPLAY_DEFAULTS[7].slot2.inputType == ControllerInput::INPUT_ROTATION_POSITIVE &&
        ControllerPlayStation::GAMEPLAY_DEFAULTS[7].slot2.controlIndex == 2,
        "PlayStation Shift Down default must use Right Stick Down");
    static_assert(ControllerPlayStation::GAMEPLAY_DEFAULTS[8].slot2.inputType == ControllerInput::INPUT_ROTATION_NEGATIVE &&
        ControllerPlayStation::GAMEPLAY_DEFAULTS[8].slot2.controlIndex == 2,
        "PlayStation Shift Up default must use Right Stick Up");

    inline void ApplyXboxDefaults() {
        for (int i = 0; i < 19; ++i) {
            uintptr_t pAction = ADDR_GAME_ACTION + (i * 52);
            std::memcpy(reinterpret_cast<void*>(pAction + 28), &ControllerXbox::GAMEPLAY_DEFAULTS[i].slot2, sizeof(ControllerSupport::JoypadBindingSlot));
            std::memcpy(reinterpret_cast<void*>(pAction + 40), &ControllerXbox::GAMEPLAY_DEFAULTS[i].slot3, sizeof(ControllerSupport::JoypadBindingSlot));
        }
    }

    inline void ApplyPSDefaults() {
        for (int i = 0; i < 19; ++i) {
            uintptr_t pAction = ADDR_GAME_ACTION + (i * 52);
            std::memcpy(reinterpret_cast<void*>(pAction + 28), &ControllerPlayStation::GAMEPLAY_DEFAULTS[i].slot2, sizeof(ControllerSupport::JoypadBindingSlot));
            std::memcpy(reinterpret_cast<void*>(pAction + 40), &ControllerPlayStation::GAMEPLAY_DEFAULTS[i].slot3, sizeof(ControllerSupport::JoypadBindingSlot));
        }
    }

    inline void ApplyDefaultsForMode(int effMode) {
        ControllerSupport::ApplyControllerDefaults(effMode);
    }

    // Manual Controls-menu Defaults. Always apply and persist the selected profile.
    inline void* __fastcall Hooked_ResetJoypadDefaults(void* pThis, void* /*edx*/) {
        using OrigFn = void* (__thiscall*)(void*);
        auto origFn = reinterpret_cast<OrigFn>(ADDR_SUB_63CD80);
        void* result = origFn(pThis);

        int effMode = ControllerSupport::GetEffectiveMode();
        if (effMode == 1 || effMode == 2) {
            ApplyDefaultsForMode(effMode);
            ControllerSupport::SaveControllerBindings();
        }
        return result;
    }

    // Startup path: restore saved bindings only.
    // Skip the game's automatic default writer here. This keeps existing
    // and imported profile bindings intact when no DAT profile is available.
    // Defaults remain available through the explicit Controls-menu reset.
    inline void* __fastcall Hooked_InitJoypadDefaults(void* /*pThis*/, void* /*edx*/) {
        ControllerSupport::LoadControllerBindings();
        return nullptr;
    }

    // Hook for sub_56E200: Restores the active controller profile after profile loading.
    inline char* __cdecl Hooked_ProfileLoadBindings(int* a1, unsigned int a2) {
        using OrigFn = char* (__cdecl*)(int*, unsigned int);
        auto origFn = reinterpret_cast<OrigFn>(ADDR_SUB_56E200);
        char* result = origFn(a1, a2);

        // Restore saved controller bindings when available.
        // Leave the deserialized profile untouched otherwise.
        ControllerSupport::LoadControllerBindings();

        return result;
    }

    inline void Init() {
        // Hook Reset to Defaults callback in Controls Menu (sub_51D6E0 at 0x0051D702)
        MemoryTools::MakeCALL(ADDR_RESET_JOYPAD_BINDS_CALL, reinterpret_cast<uintptr_t>(Hooked_ResetJoypadDefaults));

        // Startup default-writer sites now restore DAT bindings only.
        // Manual Defaults remains separate and still writes selected defaults.
        MemoryTools::MakeJMP(ADDR_INIT_JOYPAD_JMP1, reinterpret_cast<uintptr_t>(Hooked_InitJoypadDefaults));
        MemoryTools::MakeJMP(ADDR_INIT_JOYPAD_JMP2, reinterpret_cast<uintptr_t>(Hooked_InitJoypadDefaults));

        // Hook profile deserialization and restore the active controller profile
        MemoryTools::MakeCALL(ADDR_PROFILE_LOAD_BINDS_CALL, reinterpret_cast<uintptr_t>(Hooked_ProfileLoadBindings));

        // No automatic defaults are applied during startup or profile loading.
    }
}

#endif // NFSMW_CONTROLLERDEFAULTS_H
