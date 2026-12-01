#pragma once
#ifndef NFSMW_CONTROLLERPLAYSTATION_H
#define NFSMW_CONTROLLERPLAYSTATION_H

#include <cstdint>
#include "ControllerInputCommon.h"

namespace ControllerPlayStation {
    using namespace ControllerInput;

    // Internal PS event IDs. These are not raw Sony HID report offsets.
    constexpr uint32_t PINPUT_GAMEPAD_DPAD_UP = 0x00000001;
    constexpr uint32_t PINPUT_GAMEPAD_DPAD_DOWN = 0x00000002;
    constexpr uint32_t PINPUT_GAMEPAD_DPAD_LEFT = 0x00000004;
    constexpr uint32_t PINPUT_GAMEPAD_DPAD_RIGHT = 0x00000008;
    constexpr uint32_t PINPUT_GAMEPAD_CROSS = 0x00000010;
    constexpr uint32_t PINPUT_GAMEPAD_CIRCLE = 0x00000020;
    constexpr uint32_t PINPUT_GAMEPAD_SQUARE = 0x00000040;
    constexpr uint32_t PINPUT_GAMEPAD_TRIANGLE = 0x00000080;
    constexpr uint32_t PINPUT_GAMEPAD_L1 = 0x00000100;
    constexpr uint32_t PINPUT_GAMEPAD_R1 = 0x00000200;
    constexpr uint32_t PINPUT_GAMEPAD_SELECT = 0x00000400;
    constexpr uint32_t PINPUT_GAMEPAD_START = 0x00000800;
    constexpr uint32_t PINPUT_GAMEPAD_L3 = 0x00001000;
    constexpr uint32_t PINPUT_GAMEPAD_R3 = 0x00002000;
    constexpr uint32_t PINPUT_GAMEPAD_L2 = 0x00004000;
    constexpr uint32_t PINPUT_GAMEPAD_R2 = 0x00008000;

    inline constexpr BindingDescriptor JOY_EVENT_FENG_PAD_UP = MakePov(PINPUT_GAMEPAD_DPAD_UP, 0, "D-pad Up");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_PAD_DOWN = MakePov(PINPUT_GAMEPAD_DPAD_DOWN, 2, "D-pad Down");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_PAD_LEFT = MakePov(PINPUT_GAMEPAD_DPAD_LEFT, 3, "D-pad Left");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_PAD_RIGHT = MakePov(PINPUT_GAMEPAD_DPAD_RIGHT, 1, "D-pad Right");
    // The game's PlayStation DirectInput button order is:
    // Square=0, Cross=1, Circle=2, Triangle=3.
    inline constexpr BindingDescriptor JOY_EVENT_FENG_SELECT = MakeButton(PINPUT_GAMEPAD_CROSS, 1, "Cross");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_CANCEL = MakeButton(PINPUT_GAMEPAD_CIRCLE, 2, "Circle");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_BUTTON0 = MakeButton(PINPUT_GAMEPAD_TRIANGLE, 3, "Triangle");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_BUTTON1 = MakeButton(PINPUT_GAMEPAD_SQUARE, 0, "Square");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_BUTTON2 = MakeBinding(PINPUT_GAMEPAD_L2, INPUT_AXIS_NEGATIVE, 2, "L2");
    inline constexpr BindingDescriptor JOY_EVENT_FENG_BUTTON3 = MakeBinding(PINPUT_GAMEPAD_R2, INPUT_AXIS_POSITIVE, 2, "R2");
    // CatchPad exposes these physical buttons after the six face/shoulder buttons:
    // L2=6, R2=7, Select=8, Start=9, L3=10, R3=11.
    // L2/R2 axis descriptors remain unchanged above.
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_SELECT = MakeButton(PINPUT_GAMEPAD_SELECT, 8, "Select");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_START = MakeButton(PINPUT_GAMEPAD_START, 9, "Start");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_L1 = MakeButton(PINPUT_GAMEPAD_L1, 4, "L1");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_R1 = MakeButton(PINPUT_GAMEPAD_R1, 5, "R1");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_L3 = MakeButton(PINPUT_GAMEPAD_L3, 10, "L3");
    inline constexpr BindingDescriptor JOY_EVENT_SYSTEM_R3 = MakeButton(PINPUT_GAMEPAD_R3, 11, "R3");

    inline constexpr const char* JOY_EVENT_FENG_PAD_UP_NAME = "D-pad Up";
    inline constexpr const char* JOY_EVENT_FENG_PAD_DOWN_NAME = "D-pad Down";
    inline constexpr const char* JOY_EVENT_FENG_PAD_LEFT_NAME = "D-pad Left";
    inline constexpr const char* JOY_EVENT_FENG_PAD_RIGHT_NAME = "D-pad Right";
    inline constexpr const char* JOY_EVENT_FENG_SELECT_NAME = "Cross";
    inline constexpr const char* JOY_EVENT_FENG_CANCEL_NAME = "Circle";
    inline constexpr const char* JOY_EVENT_FENG_BUTTON0_NAME = "Triangle";
    inline constexpr const char* JOY_EVENT_FENG_BUTTON1_NAME = "Square";
    inline constexpr const char* JOY_EVENT_FENG_BUTTON2_NAME = "L2";
    inline constexpr const char* JOY_EVENT_FENG_BUTTON3_NAME = "R2";
    inline constexpr const char* JOY_EVENT_SYSTEM_SELECT_NAME = "Select";
    inline constexpr const char* JOY_EVENT_SYSTEM_START_NAME = "Start";
    inline constexpr const char* JOY_EVENT_SYSTEM_L1_NAME = "L1";
    inline constexpr const char* JOY_EVENT_SYSTEM_R1_NAME = "R1";
    inline constexpr const char* JOY_EVENT_SYSTEM_L3_NAME = "L3";
    inline constexpr const char* JOY_EVENT_SYSTEM_R3_NAME = "R3";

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

    // DirectInput descriptors captured from working manual rebinding:
    // R2 = Rotation Positive / control 1; L2 = Rotation Positive / control 0.
    // The previous Axis +/- / control 2 descriptors were actually the
    // right-stick horizontal directions on this PlayStation device profile.
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_GAS = MakeBinding(PINPUT_GAMEPAD_R2, INPUT_ROTATION_POSITIVE, 1, "R2");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_BRAKE = MakeBinding(PINPUT_GAMEPAD_L2, INPUT_ROTATION_POSITIVE, 0, "L2");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_STEER_LEFT = MakeBinding(0, INPUT_AXIS_NEGATIVE, 0, "Left stick Left");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_STEER_RIGHT = MakeBinding(0, INPUT_AXIS_POSITIVE, 0, "Left stick Right");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_HANDBRAKE = JOY_EVENT_FENG_SELECT;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_SPEEDBREAKER = JOY_EVENT_FENG_BUTTON1;
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_NOS = JOY_EVENT_FENG_CANCEL;
    // Right-stick vertical directions are DirectInput control 2.
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_GEAR_DOWN = MakeBinding(0, INPUT_ROTATION_POSITIVE, 2, "Right stick Down");
    inline constexpr BindingDescriptor JOY_EVENT_GAMEPLAY_GEAR_UP = MakeBinding(0, INPUT_ROTATION_NEGATIVE, 2, "Right stick Up");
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
        // Multi-digit entries must precede "Button 1". Otherwise Button 11/12
        // are incorrectly matched as Button 1 (Square) by the shared resolver.
        { "Button 10", "Start" },{ "Button 11", "L3" },{ "Button 12", "R3" },
        { "Button 9", "Select" },
        { "Button 1", "Square" },{ "Button 2", "Cross" },{ "Button 3", "Circle" },{ "Button 4", "Triangle" },
        { "Button 5", "L1" },{ "Button 6", "R1" },
        { " 10", "Start" },{ " 11", "L3" },{ " 12", "R3" },{ " 9", "Select" },
        { " 1", "Square" },{ " 2", "Cross" },{ " 3", "Circle" },{ " 4", "Triangle" },
        { " 5", "L1" },{ " 6", "R1" },
        { "Up", "D-pad Up" },{ "Down", "D-pad Down" },{ "Left", "D-pad Left" },{ "Right", "D-pad Right" },
        { "X Rotation", "Right stick" },{ "Y Rotation", "Right stick" },
        { "X Axis", "Left stick" },{ "Y Axis", "Left stick" },
        { "Z Axis", "L2 / R2" },{ "Hat Switch", "D-pad" }
    };

    inline uint32_t GetButtonMask(const PadKeyStates& pad) {
        uint32_t mask = 0;

        // CatchPad exposes PS buttons in physical DirectInput order.
        // PadKeyStates A/B/X/Y are Square/Cross/Circle/Triangle here.
        if (pad.A) mask |= PINPUT_GAMEPAD_SQUARE;
        if (pad.B) mask |= PINPUT_GAMEPAD_CROSS;
        if (pad.X) mask |= PINPUT_GAMEPAD_CIRCLE;
        if (pad.Y) mask |= PINPUT_GAMEPAD_TRIANGLE;
        if (pad.LB) mask |= PINPUT_GAMEPAD_L1;
        if (pad.RB) mask |= PINPUT_GAMEPAD_R1;
        if (pad.Select) mask |= PINPUT_GAMEPAD_SELECT;
        if (pad.Start) mask |= PINPUT_GAMEPAD_START;
        if (pad.LSClick) mask |= PINPUT_GAMEPAD_L3;
        if (pad.RSClick) mask |= PINPUT_GAMEPAD_R3;
        return mask;
    }

    inline uint32_t GetMenuAcceptIndex() { return JOY_EVENT_FENG_SELECT.gameBinding.controlIndex; }
    inline uint32_t GetMenuCancelIndex() { return JOY_EVENT_FENG_CANCEL.gameBinding.controlIndex; }
    inline uint32_t GetMenuExtraIndex() { return JOY_EVENT_FENG_BUTTON0.gameBinding.controlIndex; }

    inline double PollAction(int actionIndex, int slot, int, int, int,
        NativeActionPollFn originalPoll, bool& lastInputWasPad) {
        // Preserve the PlayStation profile's native DirectInput descriptors.
        return FilterPolledValue(originalPoll(actionIndex, slot), lastInputWasPad);
    }

    inline bool IsStartPressed(const uint8_t* buttonState) {
        // ProcessCatchPad writes the Start/Pause action at ButtonsState + 0xB0.
        // Reading buttonState[controlIndex] checks the wrong structure offset.
        return buttonState && buttonState[0xB0] != 0;
    }

    inline const char* ResolveControlsLabel(const char* source, int bindingAddress) {
        if (!source || !*source) return nullptr;

        const std::string text(source);
        const int* binding = nullptr;
        if (bindingAddress && static_cast<uintptr_t>(bindingAddress) >= 0x10000) {
            binding = reinterpret_cast<const int*>(bindingAddress);
        }

        const int inputType = binding ? binding[0] : INPUT_NONE;
        const int controlIndex = binding ? binding[2] : -1;

        // This device exposes R2 and L2 as X/Y Rotation controls,
        // not as the Z Axis controls used by the previous resolver.
        // These exact tuples came from successful manual rebinding.
        if (text.find("X Rotation") != std::string::npos && controlIndex == 0) {
            return "L2";
        }
        if (text.find("Y Rotation") != std::string::npos && controlIndex == 1) {
            return "R2";
        }

        // Z Axis and Z Rotation belong to the right stick on this profile.
        // Use input type to distinguish horizontal and vertical directions.
        if (text.find("Z Axis") != std::string::npos && controlIndex == 2) {
            if (inputType == INPUT_AXIS_NEGATIVE) return "Right stick Left";
            if (inputType == INPUT_AXIS_POSITIVE) return "Right stick Right";
            return "Right stick";
        }
        if (text.find("Z Rotation") != std::string::npos && controlIndex == 2) {
            if (inputType == INPUT_ROTATION_NEGATIVE) return "Right stick Up";
            if (inputType == INPUT_ROTATION_POSITIVE) return "Right stick Down";
            return "Right stick";
        }

        // Keep generic stick and button labels for other DirectInput names.
        if (text.find("X Rotation") != std::string::npos ||
            text.find("Y Rotation") != std::string::npos ||
            text == "Right stick") {
            return ResolveRightStickDirection(bindingAddress);
        }

        if (text.find("X Axis") != std::string::npos ||
            text.find("Y Axis") != std::string::npos ||
            text == "Left stick") {
            return ResolveLeftStickDirection(bindingAddress);
        }

        return ResolveProfileLabel(source, bindingAddress, CONTROL_LABELS,
            sizeof(CONTROL_LABELS) / sizeof(CONTROL_LABELS[0]), "L2", "R2");
    }
}

#endif // NFSMW_CONTROLLERPLAYSTATION_H
