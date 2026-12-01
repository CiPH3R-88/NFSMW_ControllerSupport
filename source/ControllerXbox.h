#pragma once
#ifndef NFSMW_CONTROLLERXBOX_H
#define NFSMW_CONTROLLERXBOX_H

#include <windows.h>
#include <cstdint>
#include "ControllerInputCommon.h"

namespace ControllerXbox {
    using namespace ControllerInput;

    // XInput digital button masks. Use SDK macros when already included.
#ifndef XINPUT_GAMEPAD_DPAD_UP
    constexpr uint32_t XINPUT_GAMEPAD_DPAD_UP = 0x0001;
#endif
#ifndef XINPUT_GAMEPAD_DPAD_DOWN
    constexpr uint32_t XINPUT_GAMEPAD_DPAD_DOWN = 0x0002;
#endif
#ifndef XINPUT_GAMEPAD_DPAD_LEFT
    constexpr uint32_t XINPUT_GAMEPAD_DPAD_LEFT = 0x0004;
#endif
#ifndef XINPUT_GAMEPAD_DPAD_RIGHT
    constexpr uint32_t XINPUT_GAMEPAD_DPAD_RIGHT = 0x0008;
#endif
#ifndef XINPUT_GAMEPAD_START
    constexpr uint32_t XINPUT_GAMEPAD_START = 0x0010;
#endif
#ifndef XINPUT_GAMEPAD_BACK
    constexpr uint32_t XINPUT_GAMEPAD_BACK = 0x0020;
#endif
#ifndef XINPUT_GAMEPAD_LEFT_THUMB
    constexpr uint32_t XINPUT_GAMEPAD_LEFT_THUMB = 0x0040;
#endif
#ifndef XINPUT_GAMEPAD_RIGHT_THUMB
    constexpr uint32_t XINPUT_GAMEPAD_RIGHT_THUMB = 0x0080;
#endif
#ifndef XINPUT_GAMEPAD_LEFT_SHOULDER
    constexpr uint32_t XINPUT_GAMEPAD_LEFT_SHOULDER = 0x0100;
#endif
#ifndef XINPUT_GAMEPAD_RIGHT_SHOULDER
    constexpr uint32_t XINPUT_GAMEPAD_RIGHT_SHOULDER = 0x0200;
#endif
#ifndef XINPUT_GAMEPAD_A
    constexpr uint32_t XINPUT_GAMEPAD_A = 0x1000;
#endif
#ifndef XINPUT_GAMEPAD_B
    constexpr uint32_t XINPUT_GAMEPAD_B = 0x2000;
#endif
#ifndef XINPUT_GAMEPAD_X
    constexpr uint32_t XINPUT_GAMEPAD_X = 0x4000;
#endif
#ifndef XINPUT_GAMEPAD_Y
    constexpr uint32_t XINPUT_GAMEPAD_Y = 0x8000;
#endif

    // XInput triggers are analog bytes, not button-mask bits.
    constexpr uint32_t XINPUT_CONTROL_LT = 0x00010000;
    constexpr uint32_t XINPUT_CONTROL_RT = 0x00020000;

    inline constexpr BindingDescriptor JOY_EVENT_FENG_PAD_UP = MakePov(XINPUT_GAMEPAD_DPAD_UP, 0, "D-pad Up");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_PAD_DOWN = MakePov(XINPUT_GAMEPAD_DPAD_DOWN, 2, "D-pad Down");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_PAD_LEFT = MakePov(XINPUT_GAMEPAD_DPAD_LEFT, 3, "D-pad Left");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_PAD_RIGHT = MakePov(XINPUT_GAMEPAD_DPAD_RIGHT, 1, "D-pad Right");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_SELECT = MakeButton(XINPUT_GAMEPAD_A, 0, "A");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_CANCEL = MakeButton(XINPUT_GAMEPAD_B, 1, "B");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_BUTTON0 = MakeButton(XINPUT_GAMEPAD_Y, 3, "Y");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_BUTTON1 = MakeButton(XINPUT_GAMEPAD_X, 2, "X");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_BUTTON2 = MakeBinding(XINPUT_CONTROL_LT, INPUT_AXIS_POSITIVE, 2, "LT");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_BUTTON3 = MakeBinding(XINPUT_CONTROL_RT, INPUT_AXIS_NEGATIVE, 2, "RT");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_SELECT = MakeButton(XINPUT_GAMEPAD_BACK, 6, "Back");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_START = MakeButton(XINPUT_GAMEPAD_START, 7, "Start");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_L1 = MakeButton(XINPUT_GAMEPAD_LEFT_SHOULDER, 4, "LB");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_R1 = MakeButton(XINPUT_GAMEPAD_RIGHT_SHOULDER, 5, "RB");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_L3 = MakeButton(XINPUT_GAMEPAD_LEFT_THUMB, 8, "LSB");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_R3 = MakeButton(XINPUT_GAMEPAD_RIGHT_THUMB, 9, "RSB");

    inline constexpr const char* JOY_EVENT_FENG_PAD_UP_NAME = "D-pad Up";
    inline constexpr const char* JOY_EVENT_FENG_PAD_DOWN_NAME = "D-pad Down";
    inline constexpr const char* JOY_EVENT_FENG_PAD_LEFT_NAME = "D-pad Left";
    inline constexpr const char* JOY_EVENT_FENG_PAD_RIGHT_NAME = "D-pad Right";
    inline constexpr const char* JOY_EVENT_FENG_SELECT_NAME = "A";
    inline constexpr const char* JOY_EVENT_FENG_CANCEL_NAME = "B";
    inline constexpr const char* JOY_EVENT_FENG_BUTTON0_NAME = "Y";
    inline constexpr const char* JOY_EVENT_FENG_BUTTON1_NAME = "X";
    inline constexpr const char* JOY_EVENT_FENG_BUTTON2_NAME = "LT";
    inline constexpr const char* JOY_EVENT_FENG_BUTTON3_NAME = "RT";
    inline constexpr const char* JOY_EVENT_SYSTEM_SELECT_NAME = "Back";
    inline constexpr const char* JOY_EVENT_SYSTEM_START_NAME = "Start";
    inline constexpr const char* JOY_EVENT_SYSTEM_L1_NAME = "LB";
    inline constexpr const char* JOY_EVENT_SYSTEM_R1_NAME = "RB";
    inline constexpr const char* JOY_EVENT_SYSTEM_L3_NAME = "LSB";
    inline constexpr const char* JOY_EVENT_SYSTEM_R3_NAME = "RSB";

    // Analog stick directions use DirectInput axis encodings.
    inline constexpr BindingDescriptor JOY_EVENT_LEFT_STICK_LEFT = MakeBinding(0, INPUT_AXIS_NEGATIVE, 0, "Left stick Left");
    inline constexpr BindingDescriptor JOY_EVENT_LEFT_STICK_RIGHT = MakeBinding(0, INPUT_AXIS_POSITIVE, 0, "Left stick Right");
    inline constexpr BindingDescriptor JOY_EVENT_LEFT_STICK_UP = MakeBinding(0, INPUT_AXIS_NEGATIVE, 1, "Left stick Up");
    inline constexpr BindingDescriptor JOY_EVENT_LEFT_STICK_DOWN = MakeBinding(0, INPUT_AXIS_POSITIVE, 1, "Left stick Down");
    inline constexpr BindingDescriptor JOY_EVENT_RIGHT_STICK_LEFT = MakeBinding(0, INPUT_ROTATION_NEGATIVE, 0, "Right stick Left");
    inline constexpr BindingDescriptor JOY_EVENT_RIGHT_STICK_RIGHT = MakeBinding(0, INPUT_ROTATION_POSITIVE, 0, "Right stick Right");
    inline constexpr BindingDescriptor JOY_EVENT_RIGHT_STICK_UP = MakeBinding(0, INPUT_ROTATION_NEGATIVE, 1, "Right stick Up");
    inline constexpr BindingDescriptor JOY_EVENT_RIGHT_STICK_DOWN = MakeBinding(0, INPUT_ROTATION_POSITIVE, 1, "Right stick Down");

    inline constexpr const char* JOY_EVENT_LEFT_STICK_LEFT_NAME = "Left stick Left";
    inline constexpr const char* JOY_EVENT_LEFT_STICK_RIGHT_NAME = "Left stick Right";
    inline constexpr const char* JOY_EVENT_LEFT_STICK_UP_NAME = "Left stick Up";
    inline constexpr const char* JOY_EVENT_LEFT_STICK_DOWN_NAME = "Left stick Down";
    inline constexpr const char* JOY_EVENT_RIGHT_STICK_LEFT_NAME = "Right stick Left";
    inline constexpr const char* JOY_EVENT_RIGHT_STICK_RIGHT_NAME = "Right stick Right";
    inline constexpr const char* JOY_EVENT_RIGHT_STICK_UP_NAME = "Right stick Up";
    inline constexpr const char* JOY_EVENT_RIGHT_STICK_DOWN_NAME = "Right stick Down";

    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_GAS = MakeBinding(XINPUT_CONTROL_RT, INPUT_AXIS_NEGATIVE, 2, "RT");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_BRAKE = MakeBinding(XINPUT_CONTROL_LT, INPUT_AXIS_POSITIVE, 2, "LT");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_STEER_LEFT = MakeBinding(0, INPUT_AXIS_NEGATIVE, 0, "Left stick Left");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_STEER_RIGHT = MakeBinding(0, INPUT_AXIS_POSITIVE, 0, "Left stick Right");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_HANDBRAKE = JOY_EVENT_FENG_SELECT;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_SPEEDBREAKER = JOY_EVENT_FENG_BUTTON1;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_NOS = JOY_EVENT_FENG_CANCEL;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_GEAR_DOWN = MakeBinding(0, INPUT_ROTATION_POSITIVE, 1, "Right stick Down");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_GEAR_UP = MakeBinding(0, INPUT_ROTATION_NEGATIVE, 1, "Right stick Up");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_RESET = JOY_EVENT_SYSTEM_SELECT;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_ENGAGE_EVENT = JOY_EVENT_FENG_PAD_UP;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_PAD_DOWN = JOY_EVENT_FENG_PAD_DOWN;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_PAD_LEFT = JOY_EVENT_FENG_PAD_LEFT;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_PAD_RIGHT = JOY_EVENT_FENG_PAD_RIGHT;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_NEXT_SONG = JOY_EVENT_SYSTEM_R3;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_CAMERA = JOY_EVENT_SYSTEM_R1;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_LOOKBACK = JOY_EVENT_FENG_BUTTON0;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_PULLBACK = MakeBinding(0, INPUT_NONE, 0, "Unassigned");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_PAUSE = JOY_EVENT_SYSTEM_START;

    // Explicit names mirror every gameplay binding for profile-specific debugging.
    inline constexpr const char* JOY_EVENT_GAMEPLAY_GAS_NAME = JOY_EVENT_GAMEPLAY_GAS.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_BRAKE_NAME = JOY_EVENT_GAMEPLAY_BRAKE.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_STEER_LEFT_NAME = JOY_EVENT_GAMEPLAY_STEER_LEFT.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_STEER_RIGHT_NAME = JOY_EVENT_GAMEPLAY_STEER_RIGHT.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_HANDBRAKE_NAME = JOY_EVENT_GAMEPLAY_HANDBRAKE.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_SPEEDBREAKER_NAME = JOY_EVENT_GAMEPLAY_SPEEDBREAKER.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_NOS_NAME = JOY_EVENT_GAMEPLAY_NOS.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_GEAR_DOWN_NAME = JOY_EVENT_GAMEPLAY_GEAR_DOWN.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_GEAR_UP_NAME = JOY_EVENT_GAMEPLAY_GEAR_UP.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_RESET_NAME = JOY_EVENT_GAMEPLAY_RESET.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_ENGAGE_EVENT_NAME = JOY_EVENT_GAMEPLAY_ENGAGE_EVENT.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_PAD_DOWN_NAME = JOY_EVENT_GAMEPLAY_PAD_DOWN.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_PAD_LEFT_NAME = JOY_EVENT_GAMEPLAY_PAD_LEFT.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_PAD_RIGHT_NAME = JOY_EVENT_GAMEPLAY_PAD_RIGHT.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_NEXT_SONG_NAME = JOY_EVENT_GAMEPLAY_NEXT_SONG.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_CAMERA_NAME = JOY_EVENT_GAMEPLAY_CAMERA.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_LOOKBACK_NAME = JOY_EVENT_GAMEPLAY_LOOKBACK.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_PULLBACK_NAME = JOY_EVENT_GAMEPLAY_PULLBACK.displayName;
    inline constexpr const char* JOY_EVENT_GAMEPLAY_PAUSE_NAME = JOY_EVENT_GAMEPLAY_PAUSE.displayName;

    inline constexpr ActionJoypadBinds GAMEPLAY_DEFAULTS[19] = {
        { ToSlot(JOY_EVENT_GAMEPLAY_GAS), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_BRAKE), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_STEER_LEFT), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_STEER_RIGHT), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_HANDBRAKE), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_SPEEDBREAKER), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_NOS), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_GEAR_DOWN), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_GEAR_UP), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_RESET), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_ENGAGE_EVENT), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_PAD_DOWN), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_PAD_LEFT), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_PAD_RIGHT), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_NEXT_SONG), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_CAMERA), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_LOOKBACK), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_PULLBACK), NoBinding() },
        { ToSlot(JOY_EVENT_GAMEPLAY_PAUSE), NoBinding() }
    };

    inline constexpr ControlLabel CONTROL_LABELS[] = {
        { "Button 1", "A" },{ "Button 2", "B" },{ "Button 3", "X" },{ "Button 4", "Y" },
        { "Button 5", "LB" },{ "Button 6", "RB" },{ "Button 7", "Back" },{ "Button 8", "Start" },
        { "Button 9", "LSB" },{ "Button 10", "RSB" },
        { " 1", "A" },{ " 2", "B" },{ " 3", "X" },{ " 4", "Y" },
        { " 5", "LB" },{ " 6", "RB" },{ " 7", "Back" },{ " 8", "Start" },
        { " 9", "LSB" },{ " 10", "RSB" },
        { "Up", "D-pad Up" },{ "Down", "D-pad Down" },{ "Left", "D-pad Left" },{ "Right", "D-pad Right" },
        { "X Rotation", "Right stick" },{ "Y Rotation", "Right stick" },
        { "X Axis", "Left stick" },{ "Y Axis", "Left stick" },
        { "Z Axis", "LT / RT" },{ "Hat Switch", "D-pad" }
    };

    inline uint32_t GetButtonMask(const PadKeyStates& pad) {
        uint32_t mask = 0;
        if (pad.A) mask |= XINPUT_GAMEPAD_A;
        if (pad.B) mask |= XINPUT_GAMEPAD_B;
        if (pad.X) mask |= XINPUT_GAMEPAD_X;
        if (pad.Y) mask |= XINPUT_GAMEPAD_Y;
        if (pad.LB) mask |= XINPUT_GAMEPAD_LEFT_SHOULDER;
        if (pad.RB) mask |= XINPUT_GAMEPAD_RIGHT_SHOULDER;
        if (pad.Select) mask |= XINPUT_GAMEPAD_BACK;
        if (pad.Start) mask |= XINPUT_GAMEPAD_START;
        if (pad.LSClick) mask |= XINPUT_GAMEPAD_LEFT_THUMB;
        if (pad.RSClick) mask |= XINPUT_GAMEPAD_RIGHT_THUMB;
        return mask;
    }

    inline uint32_t GetMenuAcceptIndex() { return JOY_EVENT_FENG_SELECT.gameBinding.controlIndex; }
    inline uint32_t GetMenuCancelIndex() { return JOY_EVENT_FENG_CANCEL.gameBinding.controlIndex; }
    inline uint32_t GetMenuExtraIndex() { return JOY_EVENT_FENG_BUTTON0.gameBinding.controlIndex; }

    struct XInputGamepad {
        WORD wButtons;
        BYTE bLeftTrigger;
        BYTE bRightTrigger;
        SHORT sThumbLX;
        SHORT sThumbLY;
        SHORT sThumbRX;
        SHORT sThumbRY;
    };
    struct XInputState {
        DWORD dwPacketNumber;
        XInputGamepad Gamepad;
    };
    using PFN_XInputGetState = DWORD(WINAPI*)(DWORD, XInputState*);
    inline PFN_XInputGetState s_GetState = nullptr;
    inline bool s_XInputInitialized = false;

    inline void InitXInput() {
        if (s_XInputInitialized) return;
        s_XInputInitialized = true;
        const char* dlls[] = { "xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll" };
        for (const char* dll : dlls) {
            HMODULE module = LoadLibraryA(dll);
            if (!module) continue;
            s_GetState = reinterpret_cast<PFN_XInputGetState>(GetProcAddress(module, "XInputGetState"));
            if (s_GetState) return;
            FreeLibrary(module);
        }
    }

    inline bool IsConnected(DWORD userIndex = 0) {
        InitXInput();
        if (!s_GetState) return false;
        XInputState state{};
        return s_GetState(userIndex, &state) == ERROR_SUCCESS;
    }

    inline bool IsStartPressed(DWORD userIndex = 0) {
        InitXInput();
        if (!s_GetState) return false;
        XInputState state{};
        return s_GetState(userIndex, &state) == ERROR_SUCCESS &&
            (state.Gamepad.wButtons & XINPUT_GAMEPAD_START) != 0;
    }

    inline double PollAction(int actionIndex, int slot, int deviceType, int deviceIndex,
        int controlIndex, NativeActionPollFn originalPoll, bool& lastInputWasPad) {
        if (controlIndex == 2 && (deviceType == INPUT_AXIS_NEGATIVE || deviceType == INPUT_AXIS_POSITIVE)) {
            InitXInput();
            if (s_GetState) {
                XInputState state{};
                if (s_GetState(static_cast<DWORD>(deviceIndex), &state) == ERROR_SUCCESS) {
                    const BYTE trigger = (deviceType == INPUT_AXIS_NEGATIVE)
                        ? state.Gamepad.bRightTrigger : state.Gamepad.bLeftTrigger;
                    return FilterPolledValue(static_cast<double>(trigger) / 255.0, lastInputWasPad);
                }
            }
        }
        return FilterPolledValue(originalPoll(actionIndex, slot), lastInputWasPad);
    }

    inline const char* ResolveControlsLabel(const char* source, int bindingAddress) {
        return ResolveProfileLabel(source, bindingAddress, CONTROL_LABELS,
            sizeof(CONTROL_LABELS) / sizeof(CONTROL_LABELS[0]), "LT", "RT");
    }
}

#endif // NFSMW_CONTROLLERXBOX_H
