#pragma once
#ifndef NFSMW_CONTROLLERSUPPORT_H
#define NFSMW_CONTROLLERSUPPORT_H

#include <windows.h>
#include <shlobj.h>
#include <cstdint>
#include <cstddef>
#include <cmath>
#include <algorithm>
#include <cstring>
#include <string>
#include <filesystem>
#include <cstdio>
#include <cstdarg>
#include <unordered_map>
#include <vector>
#include "MemoryTools.h"
#include "ControllerInputCommon.h"
#include "ControllerXbox.h"
#include "ControllerPlayStation.h"

namespace ControllerRumble {
    void RescanDevices();
}

namespace ControllerSupport {
    using ControllerInput::JoypadBindingSlot;
    using ControllerInput::ActionJoypadBinds;
    using ControllerInput::PadKeyStates;
    // Verified virtual addresses from IDA Pro
    constexpr uintptr_t ADDR_CREATE_RESOURCE_FILE = 0x0065FD30; // CreateResourceFile__FPCc16ResourceFileTypeiii
    constexpr uintptr_t ADDR_RES_BEGIN_LOADING = 0x006616F0; // BeginLoading__12ResourceFilePFi_vi
    constexpr uintptr_t ADDR_SERVICE_RES_LOADING = 0x006626B0; // ServiceResourceLoading__Fv
    constexpr uintptr_t ADDR_FENG_SET_TEXTURE_HASH = 0x00515B90; // FEngSetTextureHash__FP7FEImageUi
    constexpr uintptr_t ADDR_FENG_FOR_ALL_OBJECTS = 0x005B1560; // ForAllObjects__9FEPackageR16FEObjectCallback
    constexpr uintptr_t ADDR_FENG_SERVICE_CALL = 0x0056441F; // call site to FEngine::Update in sub_5643B0
    constexpr uintptr_t ADDR_FENG_SERVICE_TARGET = 0x005C53C0; // Update__7FEngineiUi (cFEng::Service)
    constexpr uintptr_t ADDR_MENU_REMAP = 0x00628A51; // sub_628940 menu navigation action remapping
    constexpr uintptr_t ADDR_CONTROLS_TEXT_CALL = 0x006282C8; // call sub_6280C0 in sub_628230 (5 bytes: 0x6282C8 .. 0x6282CD)
    constexpr uintptr_t ADDR_CONTROLS_TEXT_TARGET = 0x006280C0; // sub_6280C0 (FormatControllerButtonString)
    constexpr uintptr_t ADDR_START_TEXT_HASH = 0x005A313D; // SplashScreen::SplashScreen prompt text hash operand
    constexpr uintptr_t ADDR_ACTION_POLL_TARGET = 0x00628940; // Native action poll (sub_628940)
    constexpr uintptr_t ADDR_DEADZONE_X = 0x007F29B2; // sub_7F28A4 Left stick X axis write [esi + 234h]
    constexpr uintptr_t ADDR_DEADZONE_Y = 0x007F29C4; // sub_7F28A4 Left stick Y axis write [esi + 238h]
    constexpr uintptr_t ADDR_CATCH_PAD = 0x007F2AE2; // sub_7F28A4 CatchPad button handler
    constexpr uintptr_t ADDR_BUTTONS_STATE = 0x008F3448; // Base of joypad button mappings table (GetJoyPadMask)
    constexpr uintptr_t ADDR_GAME_STATE = 0x00925E90; // nGameState (3 = In-game racing simulation)
    constexpr uintptr_t ADDR_B_STRING_HASH = 0x00460BF0; // bStringHash__FPCc (EA Vatl 32-bit string hasher)
    constexpr uintptr_t ADDR_FLT_8A7A5C = 0x008A7A5C; // Static float constant in .rdata (0.0078125f = 1.0f / 128.0f)
    constexpr uintptr_t ADDR_GAME_ACTION_TABLE = 0x0091F7F4; // GameAction table (178 = Accept, 191 = Back, 295 = Secondary)
    constexpr uintptr_t ADDR_CONTROLLER_AVAILABLE = 0x00628C50; // sub_628C50 (Master check for joypad availability in controls menu)
    constexpr uintptr_t ADDR_SETUP_GAMEPLAY_CALL = 0x00529E8D; // call AddToggleOption after RacingMiniMap at the bottom of SetupGameplay (0x00529C10)
    constexpr uintptr_t ADDR_JOYPAD_PTR = 0x0091F150; // dword_91F150 (DirectInput joypad object pointer)
    constexpr uintptr_t ADDR_SAVE_BINDS_CALL = 0x0054603F; // UIOptionsPCController::NotificationMessage commit rebinds call (5 bytes)
    constexpr uintptr_t ADDR_SUB_51D590 = 0x0051D590; // sub_51D590 (Write rebinds from UI array to GameAction)
    constexpr uintptr_t ADDR_FEDATABASE = 0x0091CF90; // FEDatabase instance pointer

    // Verified FEng unplugged screen and pause controls (from IDA Pro)
    constexpr uintptr_t ADDR_CFENG_INSTANCE = 0x0091CADC; // cFEng::mInstance pointer
    constexpr uintptr_t ADDR_CFENG_PUSH_ERROR_PACKAGE = 0x00542530; // sub_542530: char __thiscall PushErrorPackage(pFEng, pkg, port, joyparam)
    constexpr uintptr_t ADDR_CFENG_POP_ERROR_PACKAGE = 0x00542610; // cFEng::PopErrorPackage(port)
    constexpr uintptr_t ADDR_FE_PRINTF = 0x005252D0; // FEPrintf(pkg, hash, fmt, ...)
    constexpr uint32_t  HASH_UNPLUGGED_GROUP = 0xB244CF71; // FEng Group in ControllerUnplugged.fng
    constexpr uint32_t  HASH_UNPLUGGED_TEXT = 0x3CF6E6CA; // FE_String object in ControllerUnplugged.fng
    constexpr uintptr_t ADDR_UNPLUGGED_STR_CALL = 0x005493E6; // ControllerUnplugged ctor call to GetLocalizedString (0x54EEFEC2)

    inline const char* __cdecl Hook_GetUnpluggedString(unsigned int /*hash*/) {
        return "The controller has been disconnected. "
            "Please reconnect a controller and press START button to continue, "
            "or press ENTER to skip and continue with keyboard.";
    }

    // Safely check if a package is currently active and in control without calling into uninitialized engine state
    inline bool IsPackageInControl(const char* name) {
        if (!name) return false;
        uintptr_t pCFEng = *reinterpret_cast<uintptr_t*>(ADDR_CFENG_INSTANCE);
        if (!pCFEng || pCFEng < 0x10000 || pCFEng == 0xFDFDFDFD) return false;
        uintptr_t pEngine = *reinterpret_cast<uintptr_t*>(pCFEng);
        if (!pEngine || pEngine < 0x10000 || pEngine == 0xFDFDFDFD) return false;

        uintptr_t pNode = *reinterpret_cast<uintptr_t*>(pEngine + 0xD8 + 0xC);
        while (pNode && pNode >= 0x10000 && pNode != 0xFDFDFDFD) {
            if (*reinterpret_cast<uintptr_t*>(pNode + 0x20)) {
                const char* pkgName = *reinterpret_cast<const char**>(pNode + 0xC);
                if (pkgName && reinterpret_cast<uintptr_t>(pkgName) >= 0x10000 && strcmp(pkgName, name) == 0) {
                    return true;
                }
            }
            pNode = *reinterpret_cast<uintptr_t*>(pNode + 8);
        }
        return false;
    }

    // String hashes for Start Screen (verified from IDA: strings in .rdata)
    constexpr uint32_t HASH_START_PROMPT_XBOX = 0xD18D4C4C; // "Press START to begin"
    constexpr uint32_t HASH_START_PROMPT_PS = 0xDC64C04C; // "Press START button"

    inline int   s_ControllerSupportMode = 3; // 0 = Off, 1 = Xbox, 2 = PlayStation, 3 = Auto Detect
    inline int   s_UserForcedMode = -1;      // -1 = Auto (follows detection), 0 = Off, 1 = Xbox, 2 = PlayStation
    inline int   s_LastDetectedType = -1;
    inline float s_LeftDeadzoneFraction = 0.15f;
    inline float s_RightDeadzoneFraction = 0.05f;
    inline bool  s_LastInputWasPad = false;
    inline std::filesystem::path s_GamePath;

    inline int GetEffectiveMode();

    inline void UpdateMenuNavigationBindings() {
        const int mode = GetEffectiveMode();
        if (mode == 1) {
            *reinterpret_cast<uint32_t*>(0x0091FABC) = ControllerXbox::GetMenuAcceptIndex();
            *reinterpret_cast<uint32_t*>(0x0091FAF0) = ControllerXbox::GetMenuCancelIndex();
            *reinterpret_cast<uint32_t*>(0x0091FC90) = ControllerXbox::GetMenuExtraIndex();
        }
        else if (mode == 2) {
            *reinterpret_cast<uint32_t*>(0x0091FABC) = ControllerPlayStation::GetMenuAcceptIndex();
            *reinterpret_cast<uint32_t*>(0x0091FAF0) = ControllerPlayStation::GetMenuCancelIndex();
            *reinterpret_cast<uint32_t*>(0x0091FC90) = ControllerPlayStation::GetMenuExtraIndex();
        }

        // FE_ACTION_B0 (action 37) is the keyboard top-row '3' Showcase action.
        // The native joypad slot is empty, so the View/Share texture alone does
        // not make the controller button functional. Bind it to Back/Select.
        // Slot 2 begins at action + 0x1C (12-byte JoypadBindingSlot).
        JoypadBindingSlot showcaseBinding = ControllerInput::NoBinding();
        if (mode == 1) {
            showcaseBinding = ControllerXbox::JOY_EVENT_SYSTEM_SELECT.gameBinding;
        }
        else if (mode == 2) {
            showcaseBinding = ControllerPlayStation::JOY_EVENT_SYSTEM_SELECT.gameBinding;
        }

        constexpr uintptr_t ACTION_TABLE_BASE = 0x0091F418;
        constexpr uintptr_t GAME_ACTION_SIZE = 52;
        constexpr int FE_ACTION_B0_INDEX = 37;
        const uintptr_t showcaseAction = ACTION_TABLE_BASE + (FE_ACTION_B0_INDEX * GAME_ACTION_SIZE);
        std::memcpy(reinterpret_cast<void*>(showcaseAction + 28),
            &showcaseBinding, sizeof(showcaseBinding));
    }

    inline WNDPROC s_OrigWndProc = nullptr;
    inline bool s_DeviceChangePending = false;
    inline bool s_UnpluggedActive = false;
    inline void HandleControllerDisconnected();

    inline void DismissUnpluggedBanner() {
        uintptr_t pCFEng = *reinterpret_cast<uintptr_t*>(ADDR_CFENG_INSTANCE);
        if (pCFEng && pCFEng >= 0x10000 && pCFEng != 0xFDFDFDFD) {
            uintptr_t pEngine = *reinterpret_cast<uintptr_t*>(pCFEng);
            if (pEngine && pEngine >= 0x10000 && pEngine != 0xFDFDFDFD) {
                // Ensure all ControllerUnplugged.fng package nodes have their control flag set (offset 0x20)
                // so the engine's QueuePackagePop recognizes the node and unlinks it cleanly
                uintptr_t pNode = *reinterpret_cast<uintptr_t*>(pEngine + 0xD8 + 0xC);
                while (pNode && pNode >= 0x10000 && pNode != 0xFDFDFDFD) {
                    const char* pkgName = *reinterpret_cast<const char**>(pNode + 0xC);
                    if (pkgName && reinterpret_cast<uintptr_t>(pkgName) >= 0x10000 && strcmp(pkgName, "ControllerUnplugged.fng") == 0) {
                        *reinterpret_cast<uint32_t*>(pNode + 0x20) = 1;
                    }
                    pNode = *reinterpret_cast<uintptr_t*>(pNode + 8);
                }
            }

            auto popPkg = reinterpret_cast<void(__thiscall*)(void*, int)>(ADDR_CFENG_POP_ERROR_PACKAGE);
            popPkg(reinterpret_cast<void*>(pCFEng), 0);
        }

        uintptr_t pFEManager = *reinterpret_cast<uintptr_t*>(0x0091CAE0);
        if (pFEManager && pFEManager >= 0x10000 && pFEManager != 0xFDFDFDFD) {
            *reinterpret_cast<uint8_t*>(pFEManager + 2) = 0; // Clear mUnplugged[0]
        }

        s_UnpluggedActive = false;
    }

    inline LRESULT CALLBACK Hook_WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
        if (Msg == WM_KEYDOWN || Msg == WM_SYSKEYDOWN || Msg == WM_LBUTTONDOWN || Msg == WM_RBUTTONDOWN) {
            s_LastInputWasPad = false;
        }
        if (Msg == WM_KEYDOWN && wParam == VK_RETURN) {
            if (s_UnpluggedActive) {
                DismissUnpluggedBanner();
                HandleControllerDisconnected();
                s_LastInputWasPad = false;
                return 0; // Consume Enter key to skip and resume with keyboard
            }
        }
        if (Msg == WM_DEVICECHANGE) {
            s_DeviceChangePending = true;
        }
        return s_OrigWndProc ? CallWindowProcA(s_OrigWndProc, hWnd, Msg, wParam, lParam)
            : DefWindowProcA(hWnd, Msg, wParam, lParam);
    }

    // Persistent controller bindings use independent Xbox and PlayStation profiles.
    // Version 5 stores both profiles in one user-files directory.
    constexpr uint32_t CONTROLLER_BINDS_MAGIC = 0x4E465342; // 'NFSB'
    constexpr uint32_t CONTROLLER_BINDS_VERSION = 5;
    constexpr uint32_t CONTROLLER_PROFILE_XBOX = 0x01;
    constexpr uint32_t CONTROLLER_PROFILE_PLAYSTATION = 0x02;
    constexpr uint32_t CONTROLLER_PROFILE_MASK =
        CONTROLLER_PROFILE_XBOX | CONTROLLER_PROFILE_PLAYSTATION;

    struct SavedJoypadProfileV5 {
        ActionJoypadBinds binds[19];
    };

    struct SavedJoypadBindingsV5 {
        uint32_t magic;
        uint32_t version;
        uint32_t headerSize;
        uint32_t fileSize;
        uint32_t profileMask;
        uint32_t rumble;       // 0 = Off, 1 = On (global setting)
        uint32_t checksum;     // FNV-1a over the complete struct with this field zeroed
        uint32_t reserved;
        SavedJoypadProfileV5 xbox;
        SavedJoypadProfileV5 playstation;
    };

    // Legacy v2 had no rumble byte. Versions 3 and 4 used the same 468-byte layout.
    struct LegacyControllerBindingsV2 {
        uint32_t magic;
        uint32_t version;
        ActionJoypadBinds binds[19];
    };

    struct LegacyControllerBindingsV3V4 {
        uint32_t magic;
        uint32_t version;
        ActionJoypadBinds binds[19];
        uint8_t rumble;
        uint8_t pad[3];
    };

    static_assert(sizeof(JoypadBindingSlot) == 12, "Unexpected joypad slot size");
    static_assert(sizeof(ActionJoypadBinds) == 24, "Unexpected action binding size");
    static_assert(sizeof(SavedJoypadProfileV5) == 456, "Unexpected controller profile size");
    static_assert(sizeof(SavedJoypadBindingsV5) == 944, "Unexpected v5 DAT size");
    static_assert(sizeof(LegacyControllerBindingsV2) == 464, "Unexpected legacy v2 DAT size");
    static_assert(sizeof(LegacyControllerBindingsV3V4) == 468, "Unexpected legacy v3/v4 DAT size");

    inline std::filesystem::path GetGameDirectory() {
        char exePath[MAX_PATH] = { 0 };
        if (!GetModuleFileNameA(NULL, exePath, MAX_PATH)) return std::filesystem::current_path();
        return std::filesystem::path(exePath).parent_path();
    }

    inline std::string ReadWidescreenUserFilesSetting(const std::filesystem::path& gameDir) {
        std::filesystem::path wsmIni = gameDir / "scripts" / "NFSMW_WideScreenMode.ini";
        if (!std::filesystem::exists(wsmIni)) {
            wsmIni = gameDir / "NFSMW_WideScreenMode.ini";
        }

        char value[MAX_PATH] = { 0 };
        GetPrivateProfileStringA("MISC", "CustomUserFilesDirectoryInGameDir", "0",
            value, MAX_PATH, wsmIni.string().c_str());

        std::string setting = value;
        const auto semicolon = setting.find(';');
        if (semicolon != std::string::npos) setting.resize(semicolon);
        const auto comment = setting.find('#');
        if (comment != std::string::npos) setting.resize(comment);
        while (!setting.empty() && (setting.back() == ' ' || setting.back() == '\t' ||
            setting.back() == '\r' || setting.back() == '\n')) setting.pop_back();
        while (!setting.empty() && (setting.front() == ' ' || setting.front() == '\t')) setting.erase(setting.begin());
        return setting;
    }

    inline std::filesystem::path GetBindsFilePath() {
        const std::filesystem::path gameDir = GetGameDirectory();
        const std::string customDir = ReadWidescreenUserFilesSetting(gameDir);

        std::filesystem::path userFilesRoot;
        if (!customDir.empty() && customDir != "0") {
            // WidescreenMode treats every non-zero value as a folder under gameDir.
            userFilesRoot = gameDir / std::filesystem::path(customDir);
        }
        else {
            char documents[MAX_PATH] = { 0 };
            if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_PERSONAL | CSIDL_FLAG_CREATE, NULL, 0, documents)) && documents[0]) {
                userFilesRoot = documents;
            }
            else {
                // Safe fallback if the Windows Documents directory cannot be resolved.
                userFilesRoot = gameDir;
            }
        }

        return userFilesRoot / "NFS Most Wanted" / "NFSMW_ControllerBinds.dat";
    }

    inline bool IsValidBindingSlot(const JoypadBindingSlot& slot) {
        if (slot.inputType < ControllerInput::INPUT_NONE ||
            slot.inputType > ControllerInput::INPUT_ROTATION_POSITIVE) return false;
        if (slot.deviceIndex < 0 || slot.deviceIndex > 255) return false;
        if (slot.controlIndex < 0 || slot.controlIndex > 255) return false;
        return true;
    }

    inline bool IsValidSavedProfile(const SavedJoypadProfileV5& profile) {
        for (int i = 0; i < 19; ++i) {
            if (!IsValidBindingSlot(profile.binds[i].slot2) ||
                !IsValidBindingSlot(profile.binds[i].slot3)) return false;
        }
        return true;
    }

    inline uint32_t CalculateBindingsChecksum(const SavedJoypadBindingsV5& input) {
        SavedJoypadBindingsV5 data = input;
        data.checksum = 0;
        const auto* bytes = reinterpret_cast<const uint8_t*>(&data);
        uint32_t hash = 2166136261u;
        for (size_t i = 0; i < sizeof(data); ++i) {
            hash ^= bytes[i];
            hash *= 16777619u;
        }
        return hash;
    }

    inline void InitializeBindingsV5(SavedJoypadBindingsV5& data) {
        std::memset(&data, 0, sizeof(data));
        data.magic = CONTROLLER_BINDS_MAGIC;
        data.version = CONTROLLER_BINDS_VERSION;
        data.headerSize = static_cast<uint32_t>(offsetof(SavedJoypadBindingsV5, xbox));
        data.fileSize = static_cast<uint32_t>(sizeof(SavedJoypadBindingsV5));
        data.rumble = 1;
    }

    inline bool ReadBindingsV5(const std::filesystem::path& path, SavedJoypadBindingsV5& data) {
        std::error_code ec;
        const auto size = std::filesystem::file_size(path, ec);
        if (ec || size != sizeof(SavedJoypadBindingsV5)) return false;

        FILE* file = nullptr;
        if (fopen_s(&file, path.string().c_str(), "rb") != 0 || !file) return false;
        const size_t readBytes = std::fread(&data, 1, sizeof(data), file);
        std::fclose(file);

        if (readBytes != sizeof(data) ||
            data.magic != CONTROLLER_BINDS_MAGIC ||
            data.version != CONTROLLER_BINDS_VERSION ||
            data.headerSize != offsetof(SavedJoypadBindingsV5, xbox) ||
            data.fileSize != sizeof(SavedJoypadBindingsV5) ||
            (data.profileMask & ~CONTROLLER_PROFILE_MASK) != 0 ||
            data.rumble > 1 ||
            data.checksum != CalculateBindingsChecksum(data)) {
            return false;
        }

        if ((data.profileMask & CONTROLLER_PROFILE_XBOX) && !IsValidSavedProfile(data.xbox)) return false;
        if ((data.profileMask & CONTROLLER_PROFILE_PLAYSTATION) && !IsValidSavedProfile(data.playstation)) return false;
        return true;
    }

    inline bool ReadLegacyBindings(const std::filesystem::path& path, LegacyControllerBindingsV3V4& data) {
        std::error_code ec;
        const auto fileSize = std::filesystem::file_size(path, ec);
        if (ec || fileSize < sizeof(uint32_t) * 2) return false;

        uint32_t header[2] = {};
        FILE* file = nullptr;
        if (fopen_s(&file, path.string().c_str(), "rb") != 0 || !file) return false;
        if (std::fread(header, sizeof(header), 1, file) != 1 || header[0] != CONTROLLER_BINDS_MAGIC) {
            std::fclose(file);
            return false;
        }

        std::memset(&data, 0, sizeof(data));
        data.magic = header[0];
        data.version = header[1];
        bool valid = false;

        if (header[1] == 2 && fileSize >= sizeof(LegacyControllerBindingsV2)) {
            valid = std::fread(data.binds, sizeof(data.binds), 1, file) == 1;
            data.rumble = 1; // v2 did not persist rumble
        }
        else if ((header[1] == 3 || header[1] == 4) && fileSize >= sizeof(LegacyControllerBindingsV3V4)) {
            valid = std::fread(data.binds, sizeof(data.binds), 1, file) == 1 &&
                std::fread(&data.rumble, sizeof(data.rumble), 1, file) == 1;
            if (data.rumble > 1) data.rumble = 1;
        }

        std::fclose(file);
        if (!valid) return false;

        for (int i = 0; i < 19; ++i) {
            if (!IsValidBindingSlot(data.binds[i].slot2) ||
                !IsValidBindingSlot(data.binds[i].slot3)) return false;
        }
        return true;
    }

    inline bool IsRecognizedBindingsFile(const std::filesystem::path& path) {
        SavedJoypadBindingsV5 current = {};
        if (ReadBindingsV5(path, current)) return true;
        LegacyControllerBindingsV3V4 legacy = {};
        return ReadLegacyBindings(path, legacy);
    }

    inline bool BackupBindingsFileOnce(const std::filesystem::path& path, const char* suffix) {
        std::error_code ec;
        if (!std::filesystem::exists(path, ec) || ec) return true;

        std::filesystem::path baseBackup = path;
        baseBackup += suffix;
        for (unsigned int index = 0; index < 100; ++index) {
            std::filesystem::path backup = baseBackup;
            if (index != 0) backup += "." + std::to_string(index);
            ec.clear();
            if (std::filesystem::exists(backup, ec)) continue;
            ec.clear();
            std::filesystem::copy_file(path, backup, std::filesystem::copy_options::none, ec);
            if (!ec) return true;
            return false;
        }
        return false;
    }

    // The old DAT did not contain a controller identifier. Infer the profile
    // only when its trigger descriptors clearly identify one; otherwise use
    // the currently active controller as the migration target.
    inline int DetectLegacyControllerProfile(const LegacyControllerBindingsV3V4& legacy, int activeMode) {
        const auto& gas = legacy.binds[0].slot2;
        const auto& brake = legacy.binds[1].slot2;
        const bool psTriggerPair =
            gas.inputType == ControllerInput::INPUT_ROTATION_POSITIVE && gas.controlIndex == 1 &&
            brake.inputType == ControllerInput::INPUT_ROTATION_POSITIVE && brake.controlIndex == 0;
        const bool xboxTriggerPair =
            gas.inputType == ControllerInput::INPUT_AXIS_NEGATIVE && gas.controlIndex == 2 &&
            brake.inputType == ControllerInput::INPUT_AXIS_POSITIVE && brake.controlIndex == 2;

        if (psTriggerPair && !xboxTriggerPair) return 2;
        if (xboxTriggerPair && !psTriggerPair) return 1;
        return (activeMode == 1 || activeMode == 2) ? activeMode : 0;
    }

    inline void RepairLegacyControllerBindings(LegacyControllerBindingsV3V4& data, int targetMode) {
        // The only automatic correction retained is the verified v3 PS
        // Select/Start corruption. All other user-chosen bindings are copied
        // verbatim during migration.
        if (data.version == 3 && targetMode == 2 &&
            data.binds[9].slot2.inputType == 2 && data.binds[9].slot2.deviceIndex == 0 && data.binds[9].slot2.controlIndex == 6 &&
            data.binds[18].slot2.inputType == 2 && data.binds[18].slot2.deviceIndex == 0 && data.binds[18].slot2.controlIndex == 7) {
            data.binds[9].slot2.controlIndex = 8;
            data.binds[18].slot2.controlIndex = 9;
        }
    }

    inline void CopyBindingsToProfile(const ActionJoypadBinds* source, SavedJoypadProfileV5& destination) {
        std::memcpy(destination.binds, source, sizeof(destination.binds));
    }

    inline void CopyProfileToGameActions(const SavedJoypadProfileV5& source) {
        for (int i = 0; i < 19; ++i) {
            const uintptr_t action = 0x0091F418 + (i * 52);
            std::memcpy(reinterpret_cast<void*>(action + 28), &source.binds[i].slot2, sizeof(JoypadBindingSlot));
            std::memcpy(reinterpret_cast<void*>(action + 40), &source.binds[i].slot3, sizeof(JoypadBindingSlot));
        }
    }

    inline SavedJoypadProfileV5* GetSavedProfile(SavedJoypadBindingsV5& data, int mode) {
        if (mode == 1) return &data.xbox;
        if (mode == 2) return &data.playstation;
        return nullptr;
    }

    inline const SavedJoypadProfileV5* GetSavedProfile(const SavedJoypadBindingsV5& data, int mode) {
        if (mode == 1) return &data.xbox;
        if (mode == 2) return &data.playstation;
        return nullptr;
    }

    inline uint32_t GetProfileMask(int mode) {
        if (mode == 1) return CONTROLLER_PROFILE_XBOX;
        if (mode == 2) return CONTROLLER_PROFILE_PLAYSTATION;
        return 0;
    }

    inline bool WriteBindingsV5(const std::filesystem::path& path, SavedJoypadBindingsV5& data) {
        data.magic = CONTROLLER_BINDS_MAGIC;
        data.version = CONTROLLER_BINDS_VERSION;
        data.headerSize = static_cast<uint32_t>(offsetof(SavedJoypadBindingsV5, xbox));
        data.fileSize = static_cast<uint32_t>(sizeof(SavedJoypadBindingsV5));
        data.checksum = 0;
        data.checksum = CalculateBindingsChecksum(data);

        std::error_code ec;
        std::filesystem::create_directories(path.parent_path(), ec);
        if (ec) return false;

        std::filesystem::path tempPath = path;
        tempPath += ".tmp";
        FILE* file = nullptr;
        if (fopen_s(&file, tempPath.string().c_str(), "wb") != 0 || !file) return false;
        const size_t written = std::fwrite(&data, 1, sizeof(data), file);
        const bool flushed = (std::fflush(file) == 0);
        const bool closed = (std::fclose(file) == 0);
        if (written != sizeof(data) || !flushed || !closed) {
            DeleteFileA(tempPath.string().c_str());
            return false;
        }

        if (!MoveFileExA(tempPath.string().c_str(), path.string().c_str(),
            MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
            DeleteFileA(tempPath.string().c_str());
            return false;
        }
        return true;
    }

    inline std::vector<std::filesystem::path> GetLegacyControllerBindingsPaths() {
        const std::filesystem::path gameDir = GetGameDirectory();
        std::vector<std::filesystem::path> paths;
        char documents[MAX_PATH] = { 0 };
        if (FAILED(SHGetFolderPathA(NULL, CSIDL_PERSONAL | CSIDL_FLAG_CREATE, NULL, 0, documents))) {
            documents[0] = 0;
        }

        // Previous releases used these locations before WidescreenMode redirection.
        if (std::filesystem::exists(gameDir / "scripts" / "settings.ini")) {
            paths.push_back(gameDir / "scripts" / "NFSMW_ControllerBinds.dat");
        }
        if (std::filesystem::exists(gameDir / "settings.ini")) {
            paths.push_back(gameDir / "NFSMW_ControllerBinds.dat");
        }
        if (std::filesystem::exists(gameDir / "SAVE" / "NFS Most Wanted")) {
            paths.push_back(gameDir / "SAVE" / "NFS Most Wanted" / "NFSMW_ControllerBinds.dat");
        }
        if (documents[0]) {
            paths.push_back(std::filesystem::path(documents) / "NFS Most Wanted" / "NFSMW_ControllerBinds.dat");
        }
        return paths;
    }

    // Relocate an old file only when the WidescreenMode-resolved canonical file
    // is absent or invalid. The old source is never deleted.
    inline bool MigrateLegacyControllerBindings() {
        const std::filesystem::path canonical = GetBindsFilePath();
        if (IsRecognizedBindingsFile(canonical)) return true;

        std::error_code ec;
        if (std::filesystem::exists(canonical, ec) && !ec) {
            if (!BackupBindingsFileOnce(canonical, ".corrupt.bak")) return false;
        }

        for (const auto& oldPath : GetLegacyControllerBindingsPaths()) {
            if (oldPath == canonical || !IsRecognizedBindingsFile(oldPath)) continue;
            ec.clear();
            std::filesystem::create_directories(canonical.parent_path(), ec);
            if (ec) return false;
            ec.clear();
            std::filesystem::copy_file(oldPath, canonical,
                std::filesystem::copy_options::overwrite_existing, ec);
            if (!ec && IsRecognizedBindingsFile(canonical)) return true;
        }
        return false;
    }

    inline bool ConvertLegacyBindingsToV5(const std::filesystem::path& path, int activeMode,
        SavedJoypadBindingsV5& converted) {
        LegacyControllerBindingsV3V4 legacy = {};
        if (!ReadLegacyBindings(path, legacy)) return false;

        const int targetMode = DetectLegacyControllerProfile(legacy, activeMode);
        if (targetMode != 1 && targetMode != 2) return false;

        RepairLegacyControllerBindings(legacy, targetMode);
        InitializeBindingsV5(converted);
        converted.rumble = legacy.rumble ? 1u : 0u;
        SavedJoypadProfileV5* target = GetSavedProfile(converted, targetMode);
        if (!target) return false;
        std::memcpy(target->binds, legacy.binds, sizeof(target->binds));
        converted.profileMask |= GetProfileMask(targetMode);

        std::error_code ec;
        if (std::filesystem::exists(path, ec) && !ec && !BackupBindingsFileOnce(path, ".legacy.bak")) {
            return false;
        }
        return true;
    }

    inline void ApplyControllerDefaults(int mode) {
        const ActionJoypadBinds* defaults = nullptr;
        if (mode == 1) defaults = ControllerXbox::GAMEPLAY_DEFAULTS;
        else if (mode == 2) defaults = ControllerPlayStation::GAMEPLAY_DEFAULTS;
        if (!defaults) return;

        for (int i = 0; i < 19; ++i) {
            const uintptr_t action = 0x0091F418 + (i * 52);
            std::memcpy(reinterpret_cast<void*>(action + 28), &defaults[i].slot2, sizeof(JoypadBindingSlot));
            std::memcpy(reinterpret_cast<void*>(action + 40), &defaults[i].slot3, sizeof(JoypadBindingSlot));
        }
    }

    inline bool SaveControllerBindings() {
        const int mode = GetEffectiveMode();
        const uint32_t profileMask = GetProfileMask(mode);
        if (!profileMask) return false; // Never persist a controller profile while mode is Off.

        MigrateLegacyControllerBindings();
        const std::filesystem::path path = GetBindsFilePath();
        SavedJoypadBindingsV5 data = {};
        bool loadedExisting = ReadBindingsV5(path, data);
        if (!loadedExisting) {
            if (!ConvertLegacyBindingsToV5(path, mode, data)) {
                // Never overwrite a recognized legacy file if its migration
                // could not complete (for example, because its backup failed).
                if (IsRecognizedBindingsFile(path)) return false;

                std::error_code ec;
                if (std::filesystem::exists(path, ec) && !ec &&
                    !BackupBindingsFileOnce(path, ".corrupt.bak")) {
                    return false;
                }
                InitializeBindingsV5(data);
            }
        }

        SavedJoypadProfileV5* activeProfile = GetSavedProfile(data, mode);
        if (!activeProfile) return false;
        for (int i = 0; i < 19; ++i) {
            const uintptr_t action = 0x0091F418 + (i * 52);
            std::memcpy(&activeProfile->binds[i].slot2, reinterpret_cast<const void*>(action + 28), sizeof(JoypadBindingSlot));
            std::memcpy(&activeProfile->binds[i].slot3, reinterpret_cast<const void*>(action + 40), sizeof(JoypadBindingSlot));
        }
        data.profileMask |= profileMask;

        // Preserve rumble Off as well as On. If the profile object is not ready,
        // retain the previous saved value (or the v5 default for a new file).
        const uintptr_t pFEDatabase = *reinterpret_cast<uintptr_t*>(ADDR_FEDATABASE);
        if (pFEDatabase && pFEDatabase >= 0x10000 && pFEDatabase != 0xFDFDFDFD) {
            const uintptr_t pProfile = *reinterpret_cast<uintptr_t*>(pFEDatabase + 0x10);
            if (pProfile && pProfile >= 0x10000 && pProfile != 0xFDFDFDFD) {
                data.rumble = (*reinterpret_cast<uint8_t*>(pProfile + 0x84) != 0) ? 1u : 0u;
            }
        }

        return WriteBindingsV5(path, data);
    }

    inline bool LoadControllerBindings() {
        MigrateLegacyControllerBindings();
        const std::filesystem::path path = GetBindsFilePath();
        const int mode = GetEffectiveMode();

        SavedJoypadBindingsV5 data = {};
        if (!ReadBindingsV5(path, data)) {
            if (!ConvertLegacyBindingsToV5(path, mode, data)) return false;
            if (!WriteBindingsV5(path, data)) return false;
        }

        // Rumble is global, independent of the currently active controller profile.
        const uintptr_t pFEDatabase = *reinterpret_cast<uintptr_t*>(ADDR_FEDATABASE);
        if (pFEDatabase && pFEDatabase >= 0x10000 && pFEDatabase != 0xFDFDFDFD) {
            const uintptr_t pProfile = *reinterpret_cast<uintptr_t*>(pFEDatabase + 0x10);
            if (pProfile && pProfile >= 0x10000 && pProfile != 0xFDFDFDFD) {
                *reinterpret_cast<uint8_t*>(pProfile + 0x84) = static_cast<uint8_t>(data.rumble);
            }
        }

        const uint32_t profileMask = GetProfileMask(mode);
        if (!profileMask || !(data.profileMask & profileMask)) return false;
        const SavedJoypadProfileV5* activeProfile = GetSavedProfile(data, mode);
        if (!activeProfile) return false;
        CopyProfileToGameActions(*activeProfile);
        return true;
    }

    inline int __fastcall Hooked_sub_51D590(void* pThis, void* /*edx*/) {
        using OrigFn = int(__thiscall*)(void*);
        auto origFn = reinterpret_cast<OrigFn>(ADDR_SUB_51D590);
        int res = origFn(pThis);
        SaveControllerBindings();
        return res;
    }

    // DirectInput 8 Device Instance structure (for hardware VID/PID extraction without dinput8.lib)
    struct DI_DeviceInstanceA {
        DWORD dwSize;
        GUID  guidInstance;
        GUID  guidProduct;
        DWORD dwDevType;
        char  tszInstanceName[260];
        char  tszProductName[260];
        GUID  guidFFDriver;
        WORD  wUsagePage;
        WORD  wUsage;
    };

    // Check if the physical DirectInput device is currently attached to the system
    inline bool IsJoypadAttached(uintptr_t pJoypad, bool force = false) {
        if (!pJoypad || pJoypad == static_cast<uintptr_t>(-4)) return false;
        if (!force) return true; // Zero-overhead in-memory check during active gameplay

        void* pDevice = *reinterpret_cast<void**>(pJoypad + 1128);
        if (!pDevice) return false;

        void** devVtbl = *reinterpret_cast<void***>(pDevice);
        if (!devVtbl || !devVtbl[15]) return false;

        DI_DeviceInstanceA di = {};
        di.dwSize = sizeof(DI_DeviceInstanceA);
        using GetDeviceInfoFn = HRESULT(__stdcall*)(void*, DI_DeviceInstanceA*);
        auto getDevInfo = reinterpret_cast<GetDeviceInfoFn>(devVtbl[15]);
        if (getDevInfo(pDevice, &di) < 0) return false;

        uintptr_t* pDInputSys = *reinterpret_cast<uintptr_t**>(0x009BB410);
        if (pDInputSys) {
            void* pDInput = reinterpret_cast<void*>(pDInputSys[45]);
            if (pDInput) {
                void** dinputVtbl = *reinterpret_cast<void***>(pDInput);
                if (dinputVtbl && dinputVtbl[5]) {
                    using GetDeviceStatusFn = HRESULT(__stdcall*)(void*, const GUID*);
                    auto getDeviceStatus = reinterpret_cast<GetDeviceStatusFn>(dinputVtbl[5]);
                    HRESULT hrStatus = getDeviceStatus(pDInput, &di.guidInstance);
                    if (hrStatus != 0) { // DI_OK is 0; DIERR_NOTATTACHED is 0x800401E3
                        return false;
                    }
                }
            }
        }

        return true;
    }

    inline uintptr_t s_LastJoypadPtr = 0;
    inline int s_CachedControllerType = 0;
    inline bool s_InitialPadConfigured = false;

    inline void HandleControllerDisconnected() {
        const int disconnectedType = (s_CachedControllerType != 0) ? s_CachedControllerType : s_LastDetectedType;
        *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR) = 0;
        *reinterpret_cast<int*>(0x009203B8) = 0;
        *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0xCC) = 0;
        *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0x13C) = 0;
        *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0xB0) = 0;
        s_LastDetectedType = 0;
        s_CachedControllerType = 0;
        s_LastJoypadPtr = 0;
        s_InitialPadConfigured = false;
        s_UserForcedMode = -1; // Reset manual override back to auto (OFF)
        s_LastInputWasPad = false; // Switch icons back to PC / Keyboard
        MemoryTools::Write<uint32_t>(ADDR_START_TEXT_HASH,
            disconnectedType == 2 ? HASH_START_PROMPT_PS : HASH_START_PROMPT_XBOX);
    }

    // Configure newly detected or connected joypad (used for cold launch and hotplug)
    inline void ConfigureConnectedJoypad() {
        uintptr_t pad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (!pad || pad == static_cast<uintptr_t>(-4)) return;

        s_LastJoypadPtr = 0;
        s_LastInputWasPad = true;

        // Acquire DirectInput device
        void* pDevice = *reinterpret_cast<void**>(pad + 1128);
        if (pDevice) {
            void** devVtbl = *reinterpret_cast<void***>(pDevice);
            if (devVtbl && devVtbl[7]) {
                using AcquireFn = HRESULT(__stdcall*)(void*);
                reinterpret_cast<AcquireFn>(devVtbl[7])(pDevice);
            }
        }

        // 1. Joypad acquisition and initialization
        auto getIO = reinterpret_cast<char* (__cdecl*)()>(0x00634370);
        if (getIO) {
            char* pIO = getIO();
            void* pInputMgr = pIO ? *reinterpret_cast<void**>(pIO + 8) : nullptr;
            if (pInputMgr) {
                using InitJoypadFn = int(__thiscall*)(void*);
                reinterpret_cast<InitJoypadFn>(0x0063F850)(pInputMgr);
            }
        }

        // Restore saved bindings when available.
        // Do not auto-apply defaults when no controller profile exists.
        // This preserves bindings supplied by the loaded game profile.
        LoadControllerBindings();

        // 2. Apply the active profile menu bindings
        UpdateMenuNavigationBindings();

        // 3. Notify rumble engine to rescan connected devices
        ControllerRumble::RescanDevices();
    }

    // Dynamically scan for newly connected gamepads when triggered
    inline void TryHotplugController(bool force = false) {
        int numPads = *reinterpret_cast<int*>(0x009203B8);
        uintptr_t currentPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (numPads > 0 && currentPad != 0 && currentPad != static_cast<uintptr_t>(-4)) {
            if (!IsJoypadAttached(currentPad, true)) {
                int gameFlow = *reinterpret_cast<int*>(ADDR_GAME_STATE);
                if (gameFlow == 6 && s_LastInputWasPad) {
                    *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR) = 0;
                    *reinterpret_cast<int*>(0x009203B8) = 0;
                    s_LastJoypadPtr = 0;
                    s_InitialPadConfigured = false;
                    if (!s_UnpluggedActive && !IsPackageInControl("Pause_Main.fng") && !IsPackageInControl("Loading.fng")) {
                        s_UnpluggedActive = true;
                        void* pFEng = *reinterpret_cast<void**>(ADDR_CFENG_INSTANCE);
                        if (pFEng) {
                            auto pushPkg = reinterpret_cast<char(__thiscall*)(void*, const char*, int, unsigned char)>(ADDR_CFENG_PUSH_ERROR_PACKAGE);
                            pushPkg(pFEng, "ControllerUnplugged.fng", 0, 1);
                        }
                    }
                }
                else {
                    HandleControllerDisconnected();
                }
                currentPad = 0;
            }
            else {
                void* pDevice = *reinterpret_cast<void**>(currentPad + 1128);
                if (pDevice) {
                    void** devVtbl = *reinterpret_cast<void***>(pDevice);
                    if (devVtbl && devVtbl[7]) {
                        using AcquireFn = HRESULT(__stdcall*)(void*);
                        reinterpret_cast<AcquireFn>(devVtbl[7])(pDevice);
                    }
                }
                if (force && !s_InitialPadConfigured) {
                    s_InitialPadConfigured = true;
                    ConfigureConnectedJoypad();
                }
                return;
            }
        }

        // Only scan when forced (e.g. WM_DEVICECHANGE, menu navigation, or user toggle)
        if (!force) {
            return;
        }

        uintptr_t* pDInputSys = *reinterpret_cast<uintptr_t**>(0x009BB410);
        if (!pDInputSys) return;

        void* pDInput = reinterpret_cast<void*>(pDInputSys[45]);
        if (!pDInput) return;

        void** vtbl = *reinterpret_cast<void***>(pDInput);
        if (!vtbl || !vtbl[4]) return;

        // Reset joypad count so newly enumerated pad assigns to slot 0 (dword_91F150[0])
        *reinterpret_cast<int*>(0x009203B8) = 0;

        using EnumDevicesFn = HRESULT(__stdcall*)(void*, DWORD, int(__stdcall*)(int, int), void*, DWORD);
        auto enumDevices = reinterpret_cast<EnumDevicesFn>(vtbl[4]);
        enumDevices(
            pDInput,
            4, // DI8DEVCLASS_GAMECTRL
            reinterpret_cast<int(__stdcall*)(int, int)>(0x007F1A6B),
            pDInputSys,
            1  // DIEDFL_ATTACHEDONLY
        );

        uintptr_t newPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (newPad && newPad != static_cast<uintptr_t>(-4)) {
            s_InitialPadConfigured = true;
            ConfigureConnectedJoypad();
        }
    }

    // Auto-detect whether a connected controller is Xbox or PlayStation layout
    inline int DetectConnectedControllerType() {
        uintptr_t pJoypad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (!pJoypad || pJoypad == static_cast<uintptr_t>(-4)) {
            s_LastJoypadPtr = 0;
            s_CachedControllerType = 0;
            return 0; // No controller connected -> OFF
        }

        // Return cached detection if joypad instance hasn't changed
        if (pJoypad == s_LastJoypadPtr && s_CachedControllerType != 0) {
            return s_CachedControllerType;
        }

        s_LastJoypadPtr = pJoypad;

        auto isPlayStationMatch = [](const char* str) -> bool {
            if (!str || !*str) return false;
            char lower[260] = { 0 };
            for (size_t i = 0; i < 259 && str[i]; ++i) {
                lower[i] = static_cast<char>(tolower(static_cast<unsigned char>(str[i])));
            }
            return strstr(lower, "dualshock") != nullptr ||
                strstr(lower, "dualsense") != nullptr ||
                strstr(lower, "playstation") != nullptr ||
                strstr(lower, "sony") != nullptr ||
                strstr(lower, "wireless controller") != nullptr ||
                strstr(lower, "ds3") != nullptr ||
                strstr(lower, "ds4") != nullptr ||
                strstr(lower, "ds5") != nullptr ||
                strstr(lower, "sixaxis") != nullptr ||
                strstr(lower, "ps3") != nullptr ||
                strstr(lower, "ps4") != nullptr ||
                strstr(lower, "ps5") != nullptr;
            };

        // 1. Try reading hardware Vendor ID via DirectInput device interface at offset +1128
        void* pDevice = *reinterpret_cast<void**>(pJoypad + 1128);
        if (pDevice) {
            void** vtbl = *reinterpret_cast<void***>(pDevice);
            if (vtbl && vtbl[15]) {
                DI_DeviceInstanceA di = {};
                di.dwSize = sizeof(DI_DeviceInstanceA);
                using GetDeviceInfoFn = HRESULT(__stdcall*)(void*, DI_DeviceInstanceA*);
                auto getDevInfo = reinterpret_cast<GetDeviceInfoFn>(vtbl[15]);
                if (getDevInfo(pDevice, &di) >= 0) {
                    uint16_t vid = static_cast<uint16_t>(di.guidProduct.Data1 & 0xFFFF);
                    if (vid == 0x054C) { // Sony Interactive Entertainment
                        s_CachedControllerType = 2;
                        return 2; // PLAYSTATION
                    }
                    if (isPlayStationMatch(di.tszProductName) || isPlayStationMatch(di.tszInstanceName)) {
                        s_CachedControllerType = 2;
                        return 2; // PLAYSTATION
                    }
                    if (vid == 0x045E) { // Microsoft
                        s_CachedControllerType = 1;
                        return 1; // XBOX
                    }
                }
            }
        }

        // 2. Intelligent pattern matching on product and instance names
        const char* prodName = reinterpret_cast<const char*>(pJoypad + 276); // tszProductName
        const char* instName = reinterpret_cast<const char*>(pJoypad + 16);  // tszInstanceName

        if (isPlayStationMatch(prodName) || isPlayStationMatch(instName)) {
            s_CachedControllerType = 2;
            return 2; // PLAYSTATION
        }

        // Default connected gamepads to Xbox (PC standard)
        s_CachedControllerType = 1;
        return 1; // XBOX
    }

    inline int GetEffectiveMode() {
        if (s_ControllerSupportMode != 3) {
            return s_ControllerSupportMode; // Forced in .ini (0, 1, or 2)
        }

        int detected = DetectConnectedControllerType();
        if (s_LastDetectedType != -1 && detected != s_LastDetectedType) {
            // Physical controller connection changed -> reset manual override so auto-detection takes over
            s_UserForcedMode = -1;
        }
        s_LastDetectedType = detected;

        if (s_UserForcedMode != -1) {
            return s_UserForcedMode; // User manually chose in Gameplay Options
        }
        return detected; // Auto-detect
    }

    // Checks whether gamepad input is currently permitted:
    // Requires effective mode > 0 (not OFF) AND joypad is present.
    inline bool IsControllerAllowed() {
        uintptr_t pJoypad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (!pJoypad || pJoypad == static_cast<uintptr_t>(-4)) {
            return false;
        }
        int effMode = GetEffectiveMode();
        return effMode > 0;
    }

    // Master hook for sub_628C50: Suppresses controller bind tab in controls menu when controller is disabled, mismatched, or unplugged
    inline BOOL __cdecl Hooked_sub_628C50() {
        TryHotplugController(true);
        uintptr_t currentPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (!currentPad || currentPad == static_cast<uintptr_t>(-4) || !IsJoypadAttached(currentPad, true)) {
            HandleControllerDisconnected();
            return FALSE;
        }
        if (!IsControllerAllowed()) {
            return FALSE;
        }
        return TRUE;
    }

    // Native EA Vatl/Bernstein string hasher (0x00460BF0)
    inline uint32_t HashString(const char* str) {
        if (!str || !*str) return 0;
        auto fn = reinterpret_cast<uint32_t(__cdecl*)(const char*)>(ADDR_B_STRING_HASH);
        return fn(str);
    }

    struct TextureMapping {
        const char* pcName;
        const char* xboxName;
        const char* psName;
        uint32_t pcHash;
        uint32_t xboxHash;
        uint32_t psHash;
    };

    inline TextureMapping s_Mappings[] = {
        { "L1",                      "XBOX_L1",                   "PS_L1",                   0, 0, 0 },
        { "PC_KEY_Q",                "XBOX_KEY_Q",                "PS_KEY_Q",                0, 0, 0 },
        { "PC_GREATERTHAN_LESSTHAN", "XBOX_GREATERTHAN_LESSTHAN", "PS_GREATERTHAN_LESSTHAN", 0, 0, 0 },
        { "R1",                      "XBOX_R1",                   "PS_R1",                   0, 0, 0 },
        { "PC_KEY_ENTER",            "XBOX_KEY_ENTER",            "PS_KEY_ENTER",            0, 0, 0 },
        { "PC_KEY_ESC_FRENCH",       "XBOX_KEY_ESC_FRENCH",       "PS_KEY_ESC_FRENCH",       0, 0, 0 },
        { "PC_KEY_ESC",              "XBOX_KEY_ESC",              "PS_KEY_ESC",              0, 0, 0 },
        { "PC_KEY_1",                "XBOX_KEY_1",                "PS_KEY_1",                0, 0, 0 },
        { "PC_KEY_2",                "XBOX_KEY_2",                "PS_KEY_2",                0, 0, 0 },
        { "PC_KEY_3",                "XBOX_KEY_3",                "PS_KEY_3",                0, 0, 0 },
        { "PC_KEY_4",                "XBOX_KEY_4",                "PS_KEY_4",                0, 0, 0 },
        { "PC_ARROW_KEYS_UP_DOWN",   "XBOX_ARROW_KEYS_UP_DOWN",   "PS_ARROW_KEYS_UP_DOWN",   0, 0, 0 },
        { "PC_LOAD",                 "XBOX_LOAD",                 "PS_LOAD",                 0, 0, 0 },
        { "PC_ARROW_KEYS",           "XBOX_ARROW_KEYS",           "PS_ARROW_KEYS",           0, 0, 0 },
    };

    // Verified from IDA: Engine resource streaming pipeline (LoadGlobalAChunks at 0x00662B30)
    // CreateResourceFile (0x0065FD30) -> ResourceFile::BeginLoading (0x006616F0) -> ServiceResourceLoading (0x006626B0)
    inline void EnsureCustomTexturesLoaded() {
        static bool s_Loaded = false;
        if (s_Loaded) return;
        s_Loaded = true;

        if (!std::filesystem::exists(s_GamePath / "GLOBAL" / "NFSMW_ControllerSupport.bin")) {
            return;
        }

        const char* targetRelPath = "GLOBAL\\NFSMW_ControllerSupport.bin";
        auto createResFn = reinterpret_cast<void* (__cdecl*)(const char*, int, int, int, int)>(ADDR_CREATE_RESOURCE_FILE);
        auto beginLoadFn = reinterpret_cast<void(__thiscall*)(void*, void*, void*)>(ADDR_RES_BEGIN_LOADING);
        auto serviceResFn = reinterpret_cast<void(__cdecl*)()>(ADDR_SERVICE_RES_LOADING);

        void* rFile = createResFn(targetRelPath, 0, 0, 0, 0);
        if (rFile) {
            beginLoadFn(rFile, nullptr, nullptr);
            serviceResFn();
        }
    }

    // Verified from IDA: FEObject::Type at offset +0x18 (FE_Image = 1), Flags at +0x1C, Handle at +0x24 (36)
    inline void ProcessFEObject(void* pObj) {
        if (!pObj) return;

        // FEObject::Type is at offset 0x18 (1 = FE_Image)
        uint32_t objType = *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(pObj) + 0x18);
        if (objType != 1) return;

        // FEImage::Handle (texture hash) is at offset 0x24
        uint32_t currentHandle = *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(pObj) + 0x24);

        for (const auto& m : s_Mappings) {
            if (currentHandle == m.pcHash || currentHandle == m.xboxHash || currentHandle == m.psHash) {
                uint32_t newHash = m.pcHash;
                int effMode = GetEffectiveMode();
                if (s_LastInputWasPad && effMode > 0) {
                    if (effMode == 1) newHash = m.xboxHash;
                    else if (effMode == 2) newHash = m.psHash;
                }

                if (newHash && newHash != currentHandle) {
                    // Direct handle & dirty flag update (Flags |= 0x2400000)
                    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(pObj) + 0x24) = newHash;
                    uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(pObj) + 0x1C);
                    *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(pObj) + 0x1C) = flags | 0x02400000;
                }
                break;
            }
        }
    }

    // Verified from IDA: FEPackage::ForAllObjects (0x005B1560) invokes callback via [eax+04h]
    struct FEObjectCallbackStruct {
        void* Destructor = nullptr;
        void* Function = nullptr;
    };

    inline char __stdcall Callback_FEObjectVisitor(void* pObj) {
        ProcessFEObject(pObj);
        return 1;
    }

    // Verified from IDA: cFEng::mInstance loaded packages linked list head at +0xE0, next at +0x04 (cFEng::MakeLoadedPackagesDirty at 0x00525A00)
    inline void UpdateActivePackages(void* pFEng) {
        if (!pFEng) return;
        EnsureCustomTexturesLoaded();

        static bool s_RumbleRestored = false;
        uintptr_t pFEDatabase = *reinterpret_cast<uintptr_t*>(ADDR_FEDATABASE);
        if (pFEDatabase) {
            uintptr_t pProfile = *reinterpret_cast<uintptr_t*>(pFEDatabase + 0x10);
            if (pProfile) {
                if (!s_RumbleRestored) {
                    s_RumbleRestored = true;
                    LoadControllerBindings();
                }
            }
        }

        int numPads = *reinterpret_cast<int*>(0x009203B8);
        uintptr_t currentPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (!s_InitialPadConfigured) {
            if (numPads > 0 && currentPad && currentPad != static_cast<uintptr_t>(-4) && IsJoypadAttached(currentPad, true)) {
                s_InitialPadConfigured = true;
                ConfigureConnectedJoypad();
            }
        }

        if (s_DeviceChangePending) {
            s_DeviceChangePending = false;
            TryHotplugController(true);
        }

        FEObjectCallbackStruct callback = { nullptr, reinterpret_cast<void*>(&Callback_FEObjectVisitor) };
        void* cbpointer = &callback;
        auto forAllFn = reinterpret_cast<char(__fastcall*)(void*, void*, void*)>(ADDR_FENG_FOR_ALL_OBJECTS);

        // Linked list of active loaded packages is at pFEng + 0xE0
        uintptr_t current = *reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(pFEng) + 0xE0);
        while (current) {
            forAllFn(reinterpret_cast<void*>(current), nullptr, &cbpointer);
            uintptr_t next = *reinterpret_cast<uintptr_t*>(current + 4);
            if (next == current || next == 0) break;
            current = next;
        }

        // Reapply the active controller profile menu bindings
        UpdateMenuNavigationBindings();

        HWND h = *reinterpret_cast<HWND*>(0x00982BF4);
        if (h && !s_OrigWndProc) {
            s_OrigWndProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrA(h, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Hook_WndProc)));
        }
    }

    // Verified from IDA: Hook site at 0x0056441F in sub_5643B0 (calls Update__7FEngineiUi at 0x005C53C0)
    inline void __fastcall Hooked_cFEng_Service(void* pThis, void* /*edx*/, uint32_t deltaTicks, uint32_t lock) {
        UpdateActivePackages(pThis);

        int gameFlow = *reinterpret_cast<int*>(ADDR_GAME_STATE); // TheGameFlowManager at 0x00925E90
        if (s_UnpluggedActive && gameFlow != 6) {
            DismissUnpluggedBanner();
        }

        if (s_UnpluggedActive) {
            // Check if user reconnected the controller
            TryHotplugController(true);

            // Check if reconnected controller pressed START to resume
            bool startPressed = false;
            const int mode = GetEffectiveMode();
            if (mode == 1) startPressed = ControllerXbox::IsStartPressed();
            uintptr_t currentPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
            if (currentPad && currentPad != static_cast<uintptr_t>(-4)) {
                const auto* buttonState = reinterpret_cast<const uint8_t*>(ADDR_BUTTONS_STATE);
                if (mode == 2) {
                    startPressed = ControllerPlayStation::IsStartPressed(buttonState);
                }
            }
            bool enterPressed = (GetAsyncKeyState(VK_RETURN) & 0x8000) != 0;
            if (startPressed || enterPressed) {
                DismissUnpluggedBanner();
                if (enterPressed && !startPressed) {
                    HandleControllerDisconnected();
                    s_LastInputWasPad = false;
                }
                else {
                    s_LastInputWasPad = true;
                }
            }
        }
        else {
            // Disconnect detection during active racing simulation
            if (gameFlow == 6 && s_LastInputWasPad) {
                static ULONGLONG s_LastConnCheckTick = 0;
                ULONGLONG now = GetTickCount64();
                if (now - s_LastConnCheckTick >= 150) {
                    s_LastConnCheckTick = now;

                    bool padConnected = false;
                    uintptr_t currentPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
                    if (currentPad && currentPad != static_cast<uintptr_t>(-4)) {
                        padConnected = IsJoypadAttached(currentPad, false);
                    }

                    if (GetEffectiveMode() == 1 && ControllerXbox::IsConnected()) {
                        padConnected = true;
                    }

                    if (!padConnected && !IsPackageInControl("Pause_Main.fng") && !IsPackageInControl("Loading.fng")) {
                        s_UnpluggedActive = true;
                        *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR) = 0;
                        *reinterpret_cast<int*>(0x009203B8) = 0;
                        s_LastJoypadPtr = 0;
                        s_InitialPadConfigured = false;
                        void* pFEng = *reinterpret_cast<void**>(ADDR_CFENG_INSTANCE);
                        if (pFEng) {
                            auto pushPkg = reinterpret_cast<char(__thiscall*)(void*, const char*, int, unsigned char)>(ADDR_CFENG_PUSH_ERROR_PACKAGE);
                            pushPkg(pFEng, "ControllerUnplugged.fng", 0, 1);
                        }
                    }
                }
            }
        }

        auto origFn = reinterpret_cast<void(__thiscall*)(void*, uint32_t, uint32_t)>(ADDR_FENG_SERVICE_TARGET);
        origFn(pThis, deltaTicks, lock);
    }

    // Text labels are resolved by the active controller profile.
    inline void __cdecl FormatControlsString(char* buffer, int a4_binding) {
        if (!buffer || !*buffer) return;
        const int mode = GetEffectiveMode();
        if (mode <= 0) return;

        // The same formatter is used by the Keyboard and controller tabs.
        // Do not run controller-label substitutions on keyboard bindings:
        // words such as "Up" and "Right" otherwise become D-pad labels,
        // and "Right Ctrl" is incorrectly shown as "D-pad Right".
        if (!a4_binding || static_cast<uintptr_t>(a4_binding) < 0x10000) return;
        const int inputType = *reinterpret_cast<const int*>(a4_binding);
        if (inputType == ControllerInput::INPUT_NONE || inputType == ControllerInput::INPUT_KEY) return;

        const char* replacement = (mode == 2)
            ? ControllerPlayStation::ResolveControlsLabel(buffer, a4_binding)
            : ControllerXbox::ResolveControlsLabel(buffer, a4_binding);
        if (replacement) strcpy_s(buffer, 64, replacement);
    }

    inline void* __cdecl Hooked_sub_6280C0(char* outBuffer, size_t bufSize, int a3, int a4) {
        auto origFn = reinterpret_cast<void* (__cdecl*)(char*, size_t, int, int)>(ADDR_CONTROLS_TEXT_TARGET);
        void* res = origFn(outBuffer, bufSize, a3, a4);
        if (outBuffer) {
            FormatControlsString(outBuffer, a4);
        }
        return res;
    }

    // Verified from IDA: Left stick proportional deadzone hooks for axis writes in sub_7F28A4
    // Left stick X axis store at 0x007F29B2 (mov [esi + 234h], eax)
    // Left stick Y axis store at 0x007F29C4 (mov [esi + 238h], edx)
    constexpr uintptr_t RET_ADDR_STICK_X = 0x007F29B8;
    constexpr uintptr_t RET_ADDR_STICK_Y = 0x007F29CA;

    inline uint32_t __cdecl FilterAxisX(uint32_t rawVal) {
        double d = (static_cast<double>(rawVal) / 65535.0) - 0.5;
        if (s_LeftDeadzoneFraction > 0.0f && std::abs(d) <= s_LeftDeadzoneFraction) d = 0.0;
        return static_cast<uint32_t>((d + 0.5) * 65535.0);
    }

    inline uint32_t __cdecl FilterAxisY(uint32_t rawVal) {
        double d = (static_cast<double>(rawVal) / 65535.0) - 0.5;
        if (s_LeftDeadzoneFraction > 0.0f && std::abs(d) <= s_LeftDeadzoneFraction) d = 0.0;
        return static_cast<uint32_t>((d + 0.5) * 65535.0);
    }

    inline void __declspec(naked) Hook_StickAxisX() {
        __asm {
            push edx
            push ecx
            push eax
            call FilterAxisX
            add esp, 4
            mov dword ptr[esi + 0x234], eax
            pop ecx
            pop edx
            jmp dword ptr[RET_ADDR_STICK_X]
        }
    }

    inline void __declspec(naked) Hook_StickAxisY() {
        __asm {
            push edx
            push ecx
            push edx
            call FilterAxisY
            add esp, 4
            mov dword ptr[esi + 0x238], eax
            pop ecx
            pop edx
            jmp dword ptr[RET_ADDR_STICK_Y]
        }
    }

    // Verified from IDA: Main input action polling call in sub_6349B0 at 0x00634B00 (calls sub_628940)
    // Filters DirectInput resting noise. Xbox triggers use XInput; PlayStation stays on DirectInput.
    constexpr uintptr_t ADDR_ACTION_POLL_CALL = 0x00634B00;

    // Apply the configured right-stick deadzone to the directional action value.
    // Xbox exposes the right stick as Rotation controls 0/1.
    // The PS profile exposes it as control 2; controls 0/1 are L2/R2.
    inline double FilterConfiguredRightStickDeadzone(double value, int deviceType,
        int controlIndex, int mode) {
        if (s_RightDeadzoneFraction <= 0.0f || value <= 0.0) return value;

        const bool rightStickBinding = mode == 1
            ? (controlIndex == 0 || controlIndex == 1) &&
            (deviceType == ControllerInput::INPUT_ROTATION_NEGATIVE ||
                deviceType == ControllerInput::INPUT_ROTATION_POSITIVE)
            : mode == 2
            ? controlIndex == 2 &&
            (deviceType == ControllerInput::INPUT_AXIS_NEGATIVE ||
                deviceType == ControllerInput::INPUT_AXIS_POSITIVE ||
                deviceType == ControllerInput::INPUT_ROTATION_NEGATIVE ||
                deviceType == ControllerInput::INPUT_ROTATION_POSITIVE)
            : false;

        if (!rightStickBinding) return value;
        const double threshold = static_cast<double>(s_RightDeadzoneFraction) * 2.0;
        return value <= threshold ? 0.0 : value;
    }

    inline double __stdcall Hooked_ActionPoll(int actionIndex, int slot) {
        const uintptr_t bindingAddress = 0x0091F418 + (actionIndex * 52) + (slot * 12);
        const int deviceType = *reinterpret_cast<int*>(bindingAddress + 4);
        auto originalPoll = reinterpret_cast<ControllerInput::NativeActionPollFn>(ADDR_ACTION_POLL_TARGET);

        if (deviceType <= 1) {
            return originalPoll(actionIndex, slot);
        }
        if (!IsControllerAllowed()) return 0.0;

        const int deviceIndex = *reinterpret_cast<int*>(bindingAddress + 8);
        const int controlIndex = *reinterpret_cast<int*>(bindingAddress + 12);
        const int mode = GetEffectiveMode();

        double value = 0.0;
        if (mode == 1) {
            value = ControllerXbox::PollAction(actionIndex, slot, deviceType,
                deviceIndex, controlIndex, originalPoll, s_LastInputWasPad);
        }
        else if (mode == 2) {
            value = ControllerPlayStation::PollAction(actionIndex, slot, deviceType,
                deviceIndex, controlIndex, originalPoll, s_LastInputWasPad);
        }
        else {
            return 0.0;
        }

        return FilterConfiguredRightStickDeadzone(value, deviceType, controlIndex, mode);
    }

    // The game's PadKeyStates exposes only ten physical DirectInput buttons.
    // Read the full DirectInput state for PlayStation's physical buttons 10/11.
    struct DirectInputJoystickState {
        LONG axes[6];
        LONG sliders[2];
        DWORD pov[4];
        BYTE buttons[32];
    };
    struct DirectInputJoystickState2 {
        DirectInputJoystickState joystick;
        BYTE extendedState[192];
    };
    static_assert(sizeof(DirectInputJoystickState) == 80,
        "DirectInput DIJOYSTATE layout must remain 80 bytes");
    static_assert(sizeof(DirectInputJoystickState2) == 272,
        "DirectInput DIJOYSTATE2 layout must remain 272 bytes");

    inline bool IsPlayStationQuitChordPressed() {
        const uintptr_t currentPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (!currentPad || currentPad == static_cast<uintptr_t>(-4)) return false;

        // The DirectInput device interface is stored at joypad + 1128.
        void* pDevice = *reinterpret_cast<void**>(currentPad + 1128);
        if (!pDevice) return false;

        void** deviceVtable = *reinterpret_cast<void***>(pDevice);
        // IDirectInputDevice8::GetDeviceState is vtable slot 9.
        if (!deviceVtable || !deviceVtable[9]) return false;

        DirectInputJoystickState2 state{};
        using GetDeviceStateFn = HRESULT(__stdcall*)(void*, DWORD, void*);
        const auto getDeviceState = reinterpret_cast<GetDeviceStateFn>(deviceVtable[9]);

        // Support both standard DirectInput joystick formats used by games.
        HRESULT result = getDeviceState(pDevice, sizeof(DirectInputJoystickState), &state.joystick);
        if (FAILED(result)) {
            result = getDeviceState(pDevice, sizeof(DirectInputJoystickState2), &state);
        }
        if (FAILED(result)) return false;

        constexpr BYTE BUTTON_DOWN = 0x80;
        constexpr int PS_L3_BUTTON_INDEX = 10;
        constexpr int PS_R3_BUTTON_INDEX = 11;
        return (state.joystick.buttons[PS_L3_BUTTON_INDEX] & BUTTON_DOWN) != 0 &&
            (state.joystick.buttons[PS_R3_BUTTON_INDEX] & BUTTON_DOWN) != 0;
    }

    // Verified from IDA: CatchPad at 0x007F2AE2 in sub_7F28A4
    // Reads controller buttons at regs.esi + 0x234, maps:
    // Select -> ButtonsState + 0xCC (0x008F3514 / World Map / Look Back)
    // X      -> ButtonsState + 0x13C (0x008F3584 / Speedbreaker)
    // Start  -> ButtonsState + 0xB0 (0x008F34F8 / Pause Menu)
    // Physical L3 + R3 together in FrontEnd (gameFlow == 3) -> synthetic Q (Quit)
    constexpr uintptr_t RET_ADDR_CATCH_PAD = 0x007F2AE9;

    inline void __cdecl ProcessCatchPad(uintptr_t esi_val) {
        if (!esi_val || esi_val == 1) return;
        if (!IsControllerAllowed()) {
            *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0xCC) = 0;
            *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0x13C) = 0;
            *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0xB0) = 0;
            return;
        }
        auto* pad = reinterpret_cast<PadKeyStates*>(esi_val + 0x234);
        if (!pad) return;

        const int mode = GetEffectiveMode();
        const uint32_t buttons = (mode == 2)
            ? ControllerPlayStation::GetButtonMask(*pad)
            : ControllerXbox::GetButtonMask(*pad);
        if (buttons != 0) s_LastInputWasPad = true;

        const auto& selectBinding = (mode == 2)
            ? ControllerPlayStation::JOY_EVENT_SYSTEM_SELECT
            : ControllerXbox::JOY_EVENT_SYSTEM_SELECT;
        const auto& speedbreakerBinding = (mode == 2)
            ? ControllerPlayStation::JOY_EVENT_FENG_BUTTON1
            : ControllerXbox::JOY_EVENT_FENG_BUTTON1;
        const auto& startBinding = (mode == 2)
            ? ControllerPlayStation::JOY_EVENT_SYSTEM_START
            : ControllerXbox::JOY_EVENT_SYSTEM_START;
        const auto& leftStickBinding = (mode == 2)
            ? ControllerPlayStation::JOY_EVENT_SYSTEM_L3
            : ControllerXbox::JOY_EVENT_SYSTEM_L3;
        const auto& rightStickBinding = (mode == 2)
            ? ControllerPlayStation::JOY_EVENT_SYSTEM_R3
            : ControllerXbox::JOY_EVENT_SYSTEM_R3;

        *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0xCC) =
            (buttons & selectBinding.controllerCode) ? 1 : 0;
        *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0x13C) =
            (buttons & speedbreakerBinding.controllerCode) ? 1 : 0;
        // The PS DirectInput layout differs from Xbox here:
        // Button 7 is R2, while Options (Button 9) lands in PadKeyStates::RSClick.
        // Forward Options through the native Start state. This produces PAD_START,
        // which the splash screen already handles without synthetic keyboard input.
        const bool startPressed = (mode == 2)
            ? (pad->RSClick != 0)
            : ((buttons & startBinding.controllerCode) != 0);
        *reinterpret_cast<int32_t*>(ADDR_BUTTONS_STATE + 0xB0) = startPressed ? 1 : 0;

        // Xbox L3/R3 are available in PadKeyStates and keep the existing path.
        // PlayStation L3/R3 are physical DirectInput buttons 10 and 11;
        // PadKeyStates::LSClick/RSClick instead represent Share/Options on PS.
        const bool quitChordPressed = (mode == 2)
            ? IsPlayStationQuitChordPressed()
            : ((buttons & leftStickBinding.controllerCode) &&
                (buttons & rightStickBinding.controllerCode));

        if (quitChordPressed) {
            int32_t gameState = *reinterpret_cast<int32_t*>(ADDR_GAME_STATE);
            if (gameState == 3) {
                BYTE vkQ = static_cast<BYTE>(VkKeyScanA('Q'));
                keybd_event(vkQ, 0, 0, 0);
                keybd_event(vkQ, 0, KEYEVENTF_KEYUP, 0);
            }
        }
    }

    inline void __declspec(naked) Hook_CatchPad() {
        __asm {
            mov dword ptr[ebp - 0x20], 1 // original instruction
            push eax
            push ecx
            push edx
            push esi
            call ProcessCatchPad
            add esp, 4
            pop edx
            pop ecx
            pop eax
            jmp dword ptr[RET_ADDR_CATCH_PAD]
        }
    }

    // Called when keyboard key or mouse movement is detected
    inline void OnKeyboardOrMouseInput() {
        s_LastInputWasPad = false;
    }

    // Gameplay Options Toggle Widget (FEToggleWidget) for Controller Selection
    inline int s_ControllerLabelHash = 0;
    inline int s_ControllerOffHash = 0;
    inline int s_ControllerXboxHash = 0;
    inline int s_ControllerPSHash = 0;
    inline unsigned int s_ControllerToggleVTable[15] = {};

    inline unsigned int HashOptionLabel(const char* str) {
        unsigned int hash = 0xFFFFFFFF;
        while (*str) {
            hash = hash * 33 + static_cast<unsigned char>(*str++);
        }
        return hash;
    }

    inline std::unordered_map<int, std::string> g_CustomLabels;
    using PFN_GetLocalizedWideString = char(__cdecl*)(wchar_t*, int, unsigned int);
    inline PFN_GetLocalizedWideString s_OrigGetLocalizedWideString = nullptr;

    inline char __cdecl Hook_GetLocalizedWideString(wchar_t* out, int size, unsigned int hash) {
        auto it = g_CustomLabels.find(static_cast<int>(hash));
        if (it != g_CustomLabels.end()) {
            std::wstring ws(it->second.begin(), it->second.end());
            wcsncpy_s(out, size, ws.c_str(), _TRUNCATE);
            return 1;
        }
        if (s_OrigGetLocalizedWideString) {
            return s_OrigGetLocalizedWideString(out, size, hash);
        }
        return reinterpret_cast<PFN_GetLocalizedWideString>(0x0057E920)(out, size, hash);
    }

    inline void RegisterLabels() {
        s_ControllerLabelHash = static_cast<int>(HashOptionLabel("OPT_GP_CONTROLLER"));
        g_CustomLabels[s_ControllerLabelHash] = "Controller";

        s_ControllerOffHash = static_cast<int>(HashOptionLabel("OPT_GP_CONTROLLER_OFF"));
        g_CustomLabels[s_ControllerOffHash] = "Off";

        s_ControllerXboxHash = static_cast<int>(HashOptionLabel("OPT_GP_CONTROLLER_XBOX"));
        g_CustomLabels[s_ControllerXboxHash] = "Xbox";

        s_ControllerPSHash = static_cast<int>(HashOptionLabel("OPT_GP_CONTROLLER_PLAYSTATION"));
        g_CustomLabels[s_ControllerPSHash] = "PlayStation";

        // Hook GetLocalizedWideString calls with chaining support
        auto hookCallSite = [](uintptr_t callSite, PFN_GetLocalizedWideString hookFn) {
            if (*reinterpret_cast<uint8_t*>(callSite) == 0xE8) {
                int32_t rel = *reinterpret_cast<int32_t*>(callSite + 1);
                uintptr_t target = (callSite + 5) + rel;
                if (!s_OrigGetLocalizedWideString && target != reinterpret_cast<uintptr_t>(hookFn)) {
                    s_OrigGetLocalizedWideString = reinterpret_cast<PFN_GetLocalizedWideString>(target);
                }
            }
            MemoryTools::MakeCALL(callSite, reinterpret_cast<uintptr_t>(hookFn));
            };

        hookCallSite(0x00515064, Hook_GetLocalizedWideString);
        hookCallSite(0x005151D4, Hook_GetLocalizedWideString);
        hookCallSite(0x00524F70, Hook_GetLocalizedWideString);
        hookCallSite(0x005A442D, Hook_GetLocalizedWideString);
    }

    inline void UpdateControllerToggleLabel(void* widget) {
        if (!widget) return;

        TryHotplugController(true);
        uintptr_t currentPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
        if (currentPad && currentPad != static_cast<uintptr_t>(-4) && !IsJoypadAttached(currentPad, true)) {
            HandleControllerDisconnected();
        }

        auto setLabel = [](void* label, int hash) {
            if (!label) return;
            *reinterpret_cast<unsigned int*>(reinterpret_cast<uintptr_t>(label) + 0x1C) |= 0x400000;
            *reinterpret_cast<int*>(reinterpret_cast<uintptr_t>(label) + 0x60) = hash;

            // FEString::pLabelCallback global at 0x0091DD08
            auto callbackObject = *reinterpret_cast<void**>(0x0091DD08);
            if (callbackObject) {
                auto callbackVTable = *reinterpret_cast<void***>(callbackObject);
                if (callbackVTable && callbackVTable[0]) {
                    using LabelCallback = void(__thiscall*)(void*, void*);
                    reinterpret_cast<LabelCallback>(callbackVTable[0])(callbackObject, label);
                }
            }

            auto& flags = *reinterpret_cast<unsigned int*>(reinterpret_cast<uintptr_t>(label) + 0x1C);
            flags = (flags & 0xFFBFFFFD) | 0x400000;
            };

        // Left column (Option Name): "Controller"
        auto* label = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(widget) + 0x2C);
        setLabel(label, s_ControllerLabelHash);

        // Right column (Option Value): "Off", "Xbox", "PlayStation" based on GetEffectiveMode()
        auto* value = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(widget) + 0x30);
        int mode = GetEffectiveMode();
        int valHash = s_ControllerOffHash;
        if (mode == 1) valHash = s_ControllerXboxHash;
        else if (mode == 2) valHash = s_ControllerPSHash;
        setLabel(value, valHash);
    }

    inline void __fastcall ControllerToggleInput(void* widget, void*, int, int actionId) {
        constexpr int ACTION_DECREMENT = static_cast<int>(0x9120409E);
        constexpr int ACTION_INCREMENT = static_cast<int>(0xB5971BF1);

        if (actionId == ACTION_DECREMENT || actionId == ACTION_INCREMENT) {
            TryHotplugController(true);
            uintptr_t currentPad = *reinterpret_cast<uintptr_t*>(ADDR_JOYPAD_PTR);
            if (currentPad && currentPad != static_cast<uintptr_t>(-4) && !IsJoypadAttached(currentPad, true)) {
                HandleControllerDisconnected();
            }
            int current = GetEffectiveMode();
            int delta = (actionId == ACTION_DECREMENT) ? -1 : 1;
            int next = current + delta;
            if (next < 0) next = 2;
            if (next > 2) next = 0;

            // Persist the profile currently active in GameAction before switching.
            if (current == 1 || current == 2) {
                SaveControllerBindings();
            }

            s_UserForcedMode = next;
            if (next == 1 || next == 2) {
                // Switch only to a saved profile when one exists.
                // Never replace imported/game-profile bindings with defaults.
                LoadControllerBindings();
            }
            UpdateMenuNavigationBindings();

            MemoryTools::Write<uint32_t>(ADDR_START_TEXT_HASH,
                next == 2 ? HASH_START_PROMPT_PS : HASH_START_PROMPT_XBOX);

            if (next == 0) {
                s_LastInputWasPad = false;
            }
            else {
                s_LastInputWasPad = true;
            }
        }

        if (widget) {
            *reinterpret_cast<unsigned char*>(reinterpret_cast<uintptr_t>(widget) + 42) = 1;
            auto vtable = *reinterpret_cast<uintptr_t**>(widget);
            if (vtable && vtable[14]) {
                using NotifyFn = void(__thiscall*)(void*, int);
                reinterpret_cast<NotifyFn>(vtable[14])(widget, actionId);
            }
            if (vtable && vtable[3]) {
                using UpdateFn = void(__thiscall*)(void*);
                reinterpret_cast<UpdateFn>(vtable[3])(widget);
            }
        }
    }

    inline unsigned int __fastcall ControllerToggleLabel(void* widget) {
        UpdateControllerToggleLabel(widget);
        return 0;
    }

    // Appends the custom Controller option at the bottom of SetupGameplay (0x00529C10) via UIWidgetMenu::AddToggleOption (0x00588570)
    inline void __fastcall AddControllerOption(void* menu, void*, void* originalWidget, bool enabled) {
        using AddToggleOptionFn = void(__thiscall*)(void*, void*, bool);

        // 1. Add original widget (RacingMiniMap)
        reinterpret_cast<AddToggleOptionFn>(0x00588570)(menu, originalWidget, enabled);

        // 2. Only add Controller option if ControllerSupport = 3 (Auto detect)
        if (s_ControllerSupportMode != 3) return;

        // 3. Allocate and construct FEToggleWidget (0x5C bytes)
        auto gameMalloc = reinterpret_cast<void* (__cdecl*)(size_t)>(0x00652AD0);
        auto toggleCtor = reinterpret_cast<void(__thiscall*)(void*, bool)>(0x00589300);
        auto toggle = gameMalloc ? gameMalloc(0x5C) : nullptr;
        if (!toggle) return;

        toggleCtor(toggle, true);
        std::memcpy(s_ControllerToggleVTable, reinterpret_cast<void*>(0x0089BDB0), sizeof(s_ControllerToggleVTable));
        s_ControllerToggleVTable[1] = reinterpret_cast<unsigned int>(&ControllerToggleInput);
        s_ControllerToggleVTable[3] = reinterpret_cast<unsigned int>(&ControllerToggleLabel);
        *reinterpret_cast<unsigned int*>(toggle) = reinterpret_cast<unsigned int>(s_ControllerToggleVTable);

        // 4. Add Controller toggle widget to menu
        reinterpret_cast<AddToggleOptionFn>(0x00588570)(menu, toggle, enabled);
    }

    // Initialize all controller support features
    inline void Init(int mode, float leftDeadzone, float rightDeadzone, const std::filesystem::path& gamePath) {
        s_ControllerSupportMode = mode;
        s_GamePath = gamePath;

        RegisterLabels();

        // Master hook for controls menu joypad availability check (sub_628C50)
        // Suppresses controller bind tab when mode is OFF (effective mode == 0)
        MemoryTools::MakeJMP(ADDR_CONTROLLER_AVAILABLE, reinterpret_cast<uintptr_t>(Hooked_sub_628C50));

        // Inject Controller option in Gameplay Options menu only if ControllerSupport == 3 (Auto Detect)
        if (s_ControllerSupportMode == 3) {
            MemoryTools::MakeCALL(ADDR_SETUP_GAMEPLAY_CALL, reinterpret_cast<uintptr_t>(AddControllerOption));
        }

        if (s_ControllerSupportMode == 0) {
            // Mode 0: strictly Keyboard only. Controller check already suppressed via Hooked_sub_628C50.
            return;
        }

        s_LastInputWasPad = true;

        if (leftDeadzone > 0.0f) {
            s_LeftDeadzoneFraction = leftDeadzone / 200.0f;
        }
        else {
            s_LeftDeadzoneFraction = 0.0f;
        }

        if (rightDeadzone > 0.0f) {
            s_RightDeadzoneFraction = rightDeadzone / 200.0f;
        }
        else {
            s_RightDeadzoneFraction = 0.0f;
        }

        // Left stick deadzone hooks (if configured)
        if (s_LeftDeadzoneFraction > 0.0f) {
            MemoryTools::MakeJMP(ADDR_DEADZONE_X, reinterpret_cast<uintptr_t>(Hook_StickAxisX), 1);
            MemoryTools::MakeJMP(ADDR_DEADZONE_Y, reinterpret_cast<uintptr_t>(Hook_StickAxisY), 1);
        }

        // Compute texture hashes once
        for (auto& m : s_Mappings) {
            m.pcHash = HashString(m.pcName);
            m.xboxHash = HashString(m.xboxName);
            m.psHash = HashString(m.psName);
        }

        // 1. Hook FEng Service call to swap UI button icons
        MemoryTools::MakeCALL(ADDR_FENG_SERVICE_CALL, reinterpret_cast<uintptr_t>(Hooked_cFEng_Service));

        // 2. Set the active controller profile menu bindings
        UpdateMenuNavigationBindings();

        // 3. Hook in-game controls menu button text formatting (5-byte call at 0x006282C8)
        MemoryTools::MakeCALL(ADDR_CONTROLS_TEXT_CALL, reinterpret_cast<uintptr_t>(Hooked_sub_6280C0));

        // 4. Hook CatchPad for Start button pause and LS+RS car reset
        MemoryTools::MakeJMP(ADDR_CATCH_PAD, reinterpret_cast<uintptr_t>(Hook_CatchPad), 2);

        // 5. Start Screen prompt text
        if (GetEffectiveMode() == 2) {
            MemoryTools::Write<uint32_t>(ADDR_START_TEXT_HASH, HASH_START_PROMPT_PS);
        }
        else {
            MemoryTools::Write<uint32_t>(ADDR_START_TEXT_HASH, HASH_START_PROMPT_XBOX);
        }

        // 6. Hook action polling in sub_6349B0 to apply resting deadzone on triggers/axes
        MemoryTools::MakeCALL(ADDR_ACTION_POLL_CALL, reinterpret_cast<uintptr_t>(Hooked_ActionPoll));

        // 7. Hook Controls Menu rebind save (UIOptionsPCController::NotificationMessage -> sub_51D590)
        MemoryTools::MakeCALL(ADDR_SAVE_BINDS_CALL, reinterpret_cast<uintptr_t>(Hooked_sub_51D590));

        // 8. Hook ControllerUnplugged dialog text string (sub_5493A0 -> GetLocalizedString)
        MemoryTools::MakeCALL(ADDR_UNPLUGGED_STR_CALL, reinterpret_cast<uintptr_t>(Hook_GetUnpluggedString));
    }
}

#endif // NFSMW_WIDESCREENFIX_CONTROLLERSUPPORT_H
