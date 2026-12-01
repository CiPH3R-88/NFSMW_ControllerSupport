#pragma once
#ifndef NFSMW_CONTROLLERINPUTCOMMON_H
#define NFSMW_CONTROLLERINPUTCOMMON_H

#include <windows.h>
#include <cstdint>
#include <cstring>
#include <string>

namespace ControllerInput {

    enum DirectInputType : int {
        INPUT_NONE = 0,
        INPUT_KEY = 1,
        INPUT_BUTTON = 2,
        INPUT_POV = 3,
        INPUT_AXIS_NEGATIVE = 4,
        INPUT_AXIS_POSITIVE = 5,
        INPUT_ROTATION_NEGATIVE = 6,
        INPUT_ROTATION_POSITIVE = 7
    };

    struct JoypadBindingSlot {
        int inputType;
        int deviceIndex;
        int controlIndex;
    };

    struct ActionJoypadBinds {
        JoypadBindingSlot slot2;
        JoypadBindingSlot slot3;
    };

    struct PadKeyStates {
        int32_t LSAxis1;
        int32_t LSAxis2;
        int32_t LTRT;
        int32_t A;
        int32_t B;
        int32_t X;
        int32_t Y;
        int32_t LB;
        int32_t RB;
        int32_t Select;
        int32_t Start;
        int32_t LSClick;
        int32_t RSClick;
    };

    struct BindingDescriptor {
        uint32_t controllerCode;
        JoypadBindingSlot gameBinding;
        const char* displayName;
    };

    struct ControlLabel {
        const char* key;
        const char* label;
    };

    using NativeActionPollFn = double(__stdcall*)(int, int);

    constexpr JoypadBindingSlot NoBinding() {
        return { INPUT_NONE, 0, 0 };
    }

    constexpr BindingDescriptor MakeBinding(uint32_t controllerCode, int inputType,
        int controlIndex, const char* displayName) {
        return { controllerCode, { inputType, 0, controlIndex }, displayName };
    }

    constexpr BindingDescriptor MakeButton(uint32_t controllerCode, int buttonIndex,
        const char* displayName) {
        return MakeBinding(controllerCode, INPUT_BUTTON, buttonIndex, displayName);
    }

    constexpr BindingDescriptor MakePov(uint32_t controllerCode, int direction,
        const char* displayName) {
        return MakeBinding(controllerCode, INPUT_POV, direction, displayName);
    }

    constexpr JoypadBindingSlot ToSlot(const BindingDescriptor& binding) {
        return binding.gameBinding;
    }

    inline double FilterPolledValue(double value, bool& lastInputWasPad) {
        if (value < 0.05) return 0.0;
        if (value >= 0.1) lastInputWasPad = true;
        return value;
    }

    inline const char* ResolveDpadDirection(const char* source, int bindingAddress) {
        if (!source || !bindingAddress || static_cast<uintptr_t>(bindingAddress) < 0x10000) {
            return "D-pad";
        }
        const auto* binding = reinterpret_cast<const int*>(bindingAddress);
        if (binding[0] != INPUT_POV) return "D-pad";
        switch (binding[2]) {
        case 0: return "D-pad Up";
        case 1: return "D-pad Right";
        case 2: return "D-pad Down";
        case 3: return "D-pad Left";
        default: return "D-pad";
        }
    }

    inline const char* ResolveRightStickDirection(int bindingAddress) {
        if (!bindingAddress || static_cast<uintptr_t>(bindingAddress) < 0x10000) return "Right stick";
        const auto* binding = reinterpret_cast<const int*>(bindingAddress);
        if (binding[2] == 1) {
            if (binding[0] == INPUT_ROTATION_NEGATIVE) return "Right stick Up";
            if (binding[0] == INPUT_ROTATION_POSITIVE) return "Right stick Down";
        }
        else if (binding[2] == 0) {
            if (binding[0] == INPUT_ROTATION_NEGATIVE) return "Right stick Left";
            if (binding[0] == INPUT_ROTATION_POSITIVE) return "Right stick Right";
        }
        return "Right stick";
    }

    inline const char* ResolveLeftStickDirection(int bindingAddress) {
        if (!bindingAddress || static_cast<uintptr_t>(bindingAddress) < 0x10000) return "Left stick";
        const auto* binding = reinterpret_cast<const int*>(bindingAddress);
        if (binding[2] == 0) {
            if (binding[0] == INPUT_AXIS_NEGATIVE) return "Left stick Left";
            if (binding[0] == INPUT_AXIS_POSITIVE) return "Left stick Right";
        }
        else if (binding[2] == 1) {
            if (binding[0] == INPUT_AXIS_NEGATIVE) return "Left stick Up";
            if (binding[0] == INPUT_AXIS_POSITIVE) return "Left stick Down";
        }
        return "Left stick";
    }

    inline const char* ResolveTriggerDirection(int bindingAddress,
        const char* leftName, const char* rightName, const char* fallback) {
        if (!bindingAddress || static_cast<uintptr_t>(bindingAddress) < 0x10000) return fallback;
        const auto* binding = reinterpret_cast<const int*>(bindingAddress);
        if (binding[2] != 2) return fallback;
        if (binding[0] == INPUT_AXIS_NEGATIVE) return rightName;
        if (binding[0] == INPUT_AXIS_POSITIVE) return leftName;
        return fallback;
    }

    inline const char* ResolveProfileLabel(const char* source, int bindingAddress,
        const ControlLabel* labels, size_t labelCount,
        const char* leftTriggerName, const char* rightTriggerName) {
        if (!source || !*source) return nullptr;
        const std::string text(source);

        if (text.find("Hat Switch") != std::string::npos || text == "D-pad") {
            return ResolveDpadDirection(source, bindingAddress);
        }
        if (text.find("Z Axis") != std::string::npos || text == "LT / RT" || text == "L2 / R2") {
            return ResolveTriggerDirection(bindingAddress, leftTriggerName, rightTriggerName,
                (leftTriggerName[0] == 'L' && leftTriggerName[1] == '2') ? "L2 / R2" : "LT / RT");
        }
        if (text.find("Rotation") != std::string::npos || text == "Right stick") {
            return ResolveRightStickDirection(bindingAddress);
        }
        if (text.find("X Axis") != std::string::npos || text.find("Y Axis") != std::string::npos || text == "Left stick") {
            return ResolveLeftStickDirection(bindingAddress);
        }

        for (size_t i = 0; i < labelCount; ++i) {
            const char* key = labels[i].key;
            size_t pos = text.find(key);
            if (pos == std::string::npos) continue;
            if ((std::strcmp(key, "Button 1") == 0 || std::strcmp(key, " 1") == 0) &&
                pos + std::strlen(key) < text.length() && text[pos + std::strlen(key)] == '0') {
                continue;
            }
            return labels[i].label;
        }
        return nullptr;
    }
}

#endif // NFSMW_CONTROLLERINPUTCOMMON_H
