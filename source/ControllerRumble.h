#pragma once
#ifndef NFSMW_CONTROLLERRUMBLE_H
#define NFSMW_CONTROLLERRUMBLE_H

#include <windows.h>
#include <setupapi.h>
extern "C" {
#include <hidsdi.h>
}
#include <cstdint>
#include <cmath>
#include <cstring>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

// Windows.Gaming.Input (WGI) via C++/WinRT
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Gaming.Input.h>

#include "MemoryTools.h"

#pragma comment(lib, "windowsapp.lib")
#pragma comment(lib, "hid.lib")
#pragma comment(lib, "setupapi.lib")

namespace ControllerRumble {

    // =========================================================================
    // RUMBLE CONFIGURATION (Edit switches and values here)
    // =========================================================================
    namespace Config {
        // Master output settings
        inline bool   Enabled                 = true;   // Master code switch
        inline float  Intensity               = 1.0f;   // Global vibration multiplier (0.0 .. 1.0+)
        inline float  LeftMotorScale          = 1.0f;   // Heavy / low-frequency body motor scale
        inline float  RightMotorScale         = 1.0f;   // Light / high-frequency body motor scale
        inline float  LeftTriggerScale        = 1.0f;   // Left impulse trigger scale (Xbox One/Series)
        inline float  RightTriggerScale       = 1.0f;   // Right impulse trigger scale (Xbox One/Series)
        inline bool   SwapMotors              = false;  // Swap left and right motor outputs

        // Feature switches (true = on, false = off)
        inline bool   EnableCollisions        = true;   // Wall, car, and object impacts
        inline bool   EnableLandings          = true;   // Jump landings and bottoming out
        inline bool   EnableScrapes           = true;   // Wall / car grinding scrapes
        inline bool   EnableSurfaces          = true;   // Road textures (cobble, grass, gravel, etc.)
        inline bool   EnableWheelSlip         = true;   // Lateral tire slip / drifting
        inline bool   EnableWheelSkid         = true;   // Longitudinal wheelspin / burnout / lockup
        inline bool   EnableNOS               = true;   // Nitrous boost vibration
        inline bool   EnableGearShifts        = true;   // Gear shift kick
        inline bool   EnableEngineRPM         = false;  // Subtle high-RPM engine texture
        inline bool   EnableBlownEngine       = true;   // Blown engine / spike strip vibration
        inline bool   EnableTriggerMotors     = true;   // Enable Xbox impulse trigger motors (WGI)

        // Surface rumble tuning (no 72 km/h cap; scales smoothly up to SurfaceMaxSpeedKmh)
        inline float  SurfaceStrength         = 0.70f;  // Max surface vibration strength (0.0 .. 1.0)
        inline float  SurfaceMinSpeedKmh      = 5.0f;   // Speed below which surface rumble is 0
        inline float  SurfaceMaxSpeedKmh      = 180.0f; // Speed at which surface reaches full intensity

        // Collision / Landing / Scrape tuning
        inline float  CollisionStrength       = 1.00f;  // Max impact pulse strength
        inline DWORD  CollisionDurationMs     = 160;    // Impact pulse duration (ms)
        inline float  LandingStrength         = 0.85f;  // Max landing pulse strength
        inline DWORD  LandingDurationMs       = 140;    // Landing pulse duration (ms)
        inline float  ScrapeStrength          = 0.65f;  // Max wall/car scrape strength
        inline float  ScrapeMaxSpeedKmh       = 100.0f; // Scrape speed for full strength

        // Tire slip / skid tuning
        inline float  SlipStrength            = 0.55f;  // Max lateral slip (drift) strength
        inline float  SlipThreshold           = 0.25f;  // Minimum slip before vibrating
        inline float  SkidStrength            = 0.65f;  // Max longitudinal skid (burnout/lockup) strength
        inline float  SkidThreshold           = 0.25f;  // Minimum skid before vibrating

        // Car / Engine / NOS / Shift tuning
        inline float  NosStrength             = 0.45f;  // NOS active vibration strength
        inline float  ShiftStrength           = 0.45f;  // Gear shift kick strength
        inline DWORD  ShiftDurationMs         = 85;     // Gear shift kick duration (ms)
        inline float  EngineStrength          = 0.20f;  // Max engine RPM vibration strength
        inline float  EngineMinRpm            = 0.65f;  // Normalized RPM (0..1) where engine rumble starts
        inline float  BlownStrength           = 0.60f;  // Blown engine / spike strip pulse strength
    }

    inline void LoadConfig(const std::string& iniPath) {
        if (iniPath.empty()) return;

        auto getBool = [&](const char* key, bool defaultVal) -> bool {
            return GetPrivateProfileIntA("RUMBLE", key, defaultVal ? 1 : 0, iniPath.c_str()) != 0;
        };

        Config::Enabled             = getBool("EnableRumble",        Config::Enabled);
        Config::EnableCollisions    = getBool("EnableCollisions",    Config::EnableCollisions);
        Config::EnableLandings      = getBool("EnableLandings",      Config::EnableLandings);
        Config::EnableScrapes       = getBool("EnableScrapes",       Config::EnableScrapes);
        Config::EnableSurfaces      = getBool("EnableSurfaces",      Config::EnableSurfaces);
        Config::EnableWheelSlip     = getBool("EnableWheelSlip",     Config::EnableWheelSlip);
        Config::EnableWheelSkid     = getBool("EnableWheelSkid",     Config::EnableWheelSkid);
        Config::EnableNOS           = getBool("EnableNOS",           Config::EnableNOS);
        Config::EnableGearShifts    = getBool("EnableGearShifts",    Config::EnableGearShifts);
        Config::EnableEngineRPM     = getBool("EnableEngineRPM",     Config::EnableEngineRPM);
        Config::EnableBlownEngine   = getBool("EnableBlownEngine",   Config::EnableBlownEngine);
        Config::EnableTriggerMotors = getBool("EnableTriggerMotors", Config::EnableTriggerMotors);
        Config::SwapMotors          = getBool("SwapMotors",          Config::SwapMotors);
    }

    // =========================================================================
    // Verified virtual addresses (NFS MW PC v1.3):
    // =========================================================================
    constexpr uintptr_t ADDR_IFEEDBACK_VTBL           = 0x008A7BD4; // Native IFeedback vtable
    constexpr uintptr_t ADDR_DOFFB_SHIFT_JMP1         = 0x006EE7F0; // LocalPlayer::DoFFB branch 1
    constexpr uintptr_t ADDR_DOFFB_SHIFT_JMP2         = 0x006EE7FF; // LocalPlayer::DoFFB branch 2
    constexpr uintptr_t ADDR_ONCOLLISION_RUMBLE_JZ    = 0x006F23EA; // LocalPlayer::OnCollision profile skip
    constexpr uintptr_t ADDR_HWND                     = 0x00982BF4; // hWnd game window pointer

    // Rescan connected rumble devices (called on hotplug / reconnect)
    inline void RescanDevices();

    // =========================================================================
    // Output Layer 1: Windows.Gaming.Input (Primary for modern controllers & triggers)
    // =========================================================================
    namespace WgiOutput {
        inline std::atomic<bool> s_WgiInitialized{ false };

        inline void EnsureInitialized() {
            if (s_WgiInitialized.load()) return;
            s_WgiInitialized.store(true);
            try {
                winrt::init_apartment(winrt::apartment_type::multi_threaded);
            }
            catch (...) {
                // Apartment may already be initialized by host or another module
            }
        }

        inline bool SendVibration(double leftMotor, double rightMotor, double leftTrigger, double rightTrigger) {
            EnsureInitialized();
            try {
                auto gamepads = winrt::Windows::Gaming::Input::Gamepad::Gamepads();
                if (gamepads.Size() == 0) return false;

                winrt::Windows::Gaming::Input::GamepadVibration vib{};
                vib.LeftMotor    = leftMotor;
                vib.RightMotor   = rightMotor;
                vib.LeftTrigger  = Config::EnableTriggerMotors ? leftTrigger : 0.0;
                vib.RightTrigger = Config::EnableTriggerMotors ? rightTrigger : 0.0;

                for (auto const& pad : gamepads) {
                    pad.Vibration(vib);
                }
                return true;
            }
            catch (...) {
                return false;
            }
        }
    }

    // =========================================================================
    // Output Layer 2: XInput Fallback (For virtual pads & legacy wrappers)
    // =========================================================================
    namespace XInputOutput {
        struct XINPUT_VIBRATION_LOCAL {
            WORD wLeftMotorSpeed;
            WORD wRightMotorSpeed;
        };

        using PFN_XInputSetState = DWORD(WINAPI*)(DWORD dwUserIndex, XINPUT_VIBRATION_LOCAL* pVibration);
        inline PFN_XInputSetState s_pXInputSetState = nullptr;
        inline bool s_Initialized = false;

        inline void EnsureInitialized() {
            if (s_Initialized) return;
            s_Initialized = true;
            const char* dlls[] = { "xinput1_4.dll", "xinput1_3.dll", "xinput9_1_0.dll" };
            for (const char* dll : dlls) {
                HMODULE h = LoadLibraryA(dll);
                if (h) {
                    s_pXInputSetState = reinterpret_cast<PFN_XInputSetState>(GetProcAddress(h, "XInputSetState"));
                    if (s_pXInputSetState) break;
                }
            }
        }

        inline void SendVibration(WORD leftSpeed, WORD rightSpeed) {
            EnsureInitialized();
            if (!s_pXInputSetState) return;

            XINPUT_VIBRATION_LOCAL vib = { leftSpeed, rightSpeed };
            for (DWORD i = 0; i < 4; ++i) {
                s_pXInputSetState(i, &vib);
            }
        }
    }

    // =========================================================================
    // Output Layer 3: Sony HID Fallback (For native USB/BT DualShock 4 & DualSense)
    // =========================================================================
    namespace SonyHid {
        enum class Family : uint8_t { DualShock4, DualSense, DualSenseEdge };

        inline uint32_t Crc32(const uint8_t* d, size_t n, uint32_t crc = 0xFFFFFFFFu) {
            for (size_t i = 0; i < n; ++i) {
                crc ^= d[i];
                for (int k = 0; k < 8; ++k) {
                    crc = (crc & 1) ? ((crc >> 1) ^ 0xEDB88320u) : (crc >> 1);
                }
            }
            return crc;
        }

        inline size_t BuildRumbleReport(Family f, bool bt, uint8_t lo, uint8_t hi, uint8_t seq, bool first, uint8_t* buf, size_t cap) {
            size_t len = 0;
            if (f == Family::DualShock4) {
                len = bt ? 78 : 32;
                if (cap < len) return 0;
                std::memset(buf, 0, len);
                const size_t c = bt ? 3 : 1;
                if (bt) {
                    buf[0] = 0x11;
                    buf[1] = 0xC0;
                }
                else {
                    buf[0] = 0x05;
                }
                buf[c + 0] = 0x01; // valid_flag0: motors only
                buf[c + 3] = hi;   // right (small) motor
                buf[c + 4] = lo;   // left (large) motor
            }
            else {
                len = bt ? 78 : 48;
                if (cap < len) return 0;
                std::memset(buf, 0, len);
                size_t c = 1;
                if (bt) {
                    buf[0] = 0x31;
                    buf[1] = static_cast<uint8_t>((seq & 0x0F) << 4);
                    buf[2] = 0x10;
                    c = 3;
                }
                else {
                    buf[0] = 0x02;
                }
                buf[c + 0] = 0x03; // compatible vibration | haptics select
                buf[c + 2] = hi;
                buf[c + 3] = lo;
                buf[c + 38] = static_cast<uint8_t>(0x04 | (first ? 0x02 : 0x00));
                if (first) buf[c + 41] = 0x02;
            }

            if (bt) {
                const uint8_t head = 0xA2;
                uint32_t crc = Crc32(&head, 1);
                crc = ~Crc32(buf, len - 4, crc);
                buf[len - 4] = static_cast<uint8_t>(crc);
                buf[len - 3] = static_cast<uint8_t>(crc >> 8);
                buf[len - 2] = static_cast<uint8_t>(crc >> 16);
                buf[len - 1] = static_cast<uint8_t>(crc >> 24);
            }
            return len;
        }

        struct Device {
            std::wstring path;
            HANDLE file = INVALID_HANDLE_VALUE;
            Family family = Family::DualShock4;
            bool bt = false;
            size_t outLen = 32;
            std::thread writer;
            std::atomic<bool> stop{ false };
            std::atomic<bool> dead{ false };
            std::mutex om;
            std::condition_variable ocv;
            uint8_t wantLo = 0, wantHi = 0;
            bool dirty = false;
            bool first = true;
            uint8_t seq = 0;
            int writeMethod = 0; // 0: WriteFile exact, 1: WriteFile padded, 2: HidD_SetOutputReport, 3: failed

            ~Device() {
                stop = true;
                ocv.notify_all();
                if (file != INVALID_HANDLE_VALUE) CancelIoEx(file, nullptr);
                if (writer.joinable()) writer.join();
                if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
            }
        };

        inline std::mutex s_ListMutex;
        inline std::vector<std::shared_ptr<Device>> s_Devices;
        inline ULONGLONG s_NextScanMs = 0;

        inline bool WriteReport(Device* d, uint8_t* r, size_t len) {
            auto writeFile = [&](const uint8_t* data, size_t n) {
                OVERLAPPED ov{};
                ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
                if (!ov.hEvent) return false;
                DWORD wrote = 0;
                BOOL ok = WriteFile(d->file, data, static_cast<DWORD>(n), &wrote, &ov);
                if (!ok && GetLastError() == ERROR_IO_PENDING) {
                    if (WaitForSingleObject(ov.hEvent, 200) == WAIT_OBJECT_0) {
                        ok = GetOverlappedResult(d->file, &ov, &wrote, FALSE);
                    }
                    else {
                        CancelIoEx(d->file, &ov);
                    }
                }
                CloseHandle(ov.hEvent);
                return ok != FALSE;
            };

            for (int method = d->writeMethod; method < 3; ++method) {
                bool ok = false;
                if (method == 0) {
                    ok = writeFile(r, len);
                }
                else if (method == 1) {
                    if (d->outLen > len) {
                        std::vector<uint8_t> padded(d->outLen, 0);
                        std::memcpy(padded.data(), r, len);
                        ok = writeFile(padded.data(), padded.size());
                    }
                }
                else {
                    ok = HidD_SetOutputReport(d->file, r, static_cast<ULONG>(len)) != FALSE;
                }
                if (ok) {
                    d->writeMethod = method;
                    return true;
                }
            }
            d->writeMethod = 3;
            d->dead = true;
            return false;
        }

        inline void WriteLoop(Device* d) {
            uint8_t r[96];
            while (!d->stop && !d->dead) {
                uint8_t lo = 0, hi = 0;
                bool isFirst = false;
                {
                    std::unique_lock<std::mutex> lock(d->om);
                    d->ocv.wait_for(lock, std::chrono::milliseconds(500), [&] {
                        return d->dirty || d->stop || d->dead;
                    });
                    if (d->stop || d->dead) break;
                    if (!d->dirty && d->wantLo == 0 && d->wantHi == 0) continue;
                    d->dirty = false;
                    lo = d->wantLo;
                    hi = d->wantHi;
                    isFirst = d->first;
                    d->first = false;
                }
                if (d->writeMethod == 3) continue;
                const size_t len = BuildRumbleReport(d->family, d->bt, lo, hi, d->seq++, isFirst, r, sizeof(r));
                if (len) WriteReport(d, r, len);
                Sleep(8);
            }
        }

        inline void TryOpen(const std::wstring& path) {
            HANDLE f = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
                FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                OPEN_EXISTING, FILE_FLAG_OVERLAPPED, nullptr);
            if (f == INVALID_HANDLE_VALUE) return;

            HIDD_ATTRIBUTES a{};
            a.Size = sizeof(a);
            Family fam = Family::DualShock4;
            bool match = false;
            if (HidD_GetAttributes(f, &a) && a.VendorID == 0x054C) {
                if (a.ProductID == 0x05C4 || a.ProductID == 0x09CC || a.ProductID == 0x0BA0) {
                    fam = Family::DualShock4;
                    match = true;
                }
                else if (a.ProductID == 0x0CE6) {
                    fam = Family::DualSense;
                    match = true;
                }
                else if (a.ProductID == 0x0DF2) {
                    fam = Family::DualSenseEdge;
                    match = true;
                }
            }

            HIDP_CAPS caps{};
            if (match) {
                PHIDP_PREPARSED_DATA pre = nullptr;
                if (HidD_GetPreparsedData(f, &pre)) {
                    HidP_GetCaps(pre, &caps);
                    HidD_FreePreparsedData(pre);
                }
            }

            if (!match || caps.UsagePage != 0x01 || (caps.Usage != 0x05 && caps.Usage != 0x04) || caps.InputReportByteLength == 0) {
                CloseHandle(f);
                return;
            }

            auto d = std::make_shared<Device>();
            d->path = path;
            d->file = f;
            d->family = fam;
            d->outLen = caps.OutputReportByteLength;
            d->bt = caps.InputReportByteLength != 64;
            Device* raw = d.get();
            d->writer = std::thread([raw] { WriteLoop(raw); });

            std::lock_guard<std::mutex> lock(s_ListMutex);
            s_Devices.push_back(std::move(d));
        }

        inline void ScanIfNeeded() {
            if (s_NextScanMs != 0) return;
            s_NextScanMs = ~0ULL;

            {
                std::lock_guard<std::mutex> lock(s_ListMutex);
                s_Devices.erase(
                    std::remove_if(s_Devices.begin(), s_Devices.end(), [](const auto& d) { return d->dead.load(); }),
                    s_Devices.end()
                );
            }

            GUID hid{};
            HidD_GetHidGuid(&hid);
            HDEVINFO set = SetupDiGetClassDevsW(&hid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
            if (set == INVALID_HANDLE_VALUE) return;

            SP_DEVICE_INTERFACE_DATA iface{};
            iface.cbSize = sizeof(iface);
            for (DWORD i = 0; SetupDiEnumDeviceInterfaces(set, nullptr, &hid, i, &iface); ++i) {
                DWORD need = 0;
                SetupDiGetDeviceInterfaceDetailW(set, &iface, nullptr, 0, &need, nullptr);
                if (need == 0) continue;
                std::vector<uint8_t> buf(need);
                auto* detail = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buf.data());
                detail->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
                if (!SetupDiGetDeviceInterfaceDetailW(set, &iface, detail, need, nullptr, nullptr)) continue;

                std::wstring path = detail->DevicePath;
                std::wstring lower = path;
                for (auto& c : lower) c = static_cast<wchar_t>(towlower(c));
                if (lower.find(L"vid_054c") == std::wstring::npos && lower.find(L"054c") == std::wstring::npos) continue;

                bool already = false;
                {
                    std::lock_guard<std::mutex> lock(s_ListMutex);
                    for (const auto& d : s_Devices) {
                        if (d->path == path) { already = true; break; }
                    }
                }
                if (!already) TryOpen(path);
            }
            SetupDiDestroyDeviceInfoList(set);
        }

        inline void SetRumble(uint8_t lo, uint8_t hi) {
            std::lock_guard<std::mutex> lock(s_ListMutex);
            for (auto& d : s_Devices) {
                if (d->dead) continue;
                std::lock_guard<std::mutex> dl(d->om);
                if (d->wantLo == lo && d->wantHi == hi && !d->first) continue;
                d->wantLo = lo;
                d->wantHi = hi;
                d->dirty = true;
                d->ocv.notify_all();
            }
        }
    }

    // Master Dispatcher: WGI (4-motor) + XInput (PC Remote Receiver / Virtual pads) + Sony HID
    inline void SendVibrationAll(double leftMotor, double rightMotor, double leftTrigger, double rightTrigger) {
        // 1. Windows.Gaming.Input (4-motor modern controllers / impulse triggers)
        WgiOutput::SendVibration(leftMotor, rightMotor, leftTrigger, rightTrigger);

        // 2. XInput (Xbox 360, PC Remote Receiver, virtual controllers)
        float mixedLeft  = (std::min)(1.0f, static_cast<float>(leftMotor  + leftTrigger  * 0.45));
        float mixedRight = (std::min)(1.0f, static_cast<float>(rightMotor + rightTrigger * 0.45));
        WORD wl = static_cast<WORD>(mixedLeft * 65535.0f);
        WORD wr = static_cast<WORD>(mixedRight * 65535.0f);
        XInputOutput::SendVibration(wl, wr);

        // 3. Native Sony HID
        SonyHid::ScanIfNeeded();
        uint8_t lo = static_cast<uint8_t>(leftMotor * 255.0);
        uint8_t hi = static_cast<uint8_t>(rightMotor * 255.0);
        SonyHid::SetRumble(lo, hi);
    }

    inline void RescanDevices() {
        SonyHid::s_NextScanMs = 0;
        SonyHid::ScanIfNeeded();
    }

    inline bool IsRumbleEnabledInProfile() {
        if (!Config::Enabled) return false;
        uintptr_t pFEDatabase = *reinterpret_cast<uintptr_t*>(0x0091CF90);
        if (pFEDatabase) {
            uintptr_t pProfile = *reinterpret_cast<uintptr_t*>(pFEDatabase + 0x10);
            if (pProfile) {
                return *reinterpret_cast<uint8_t*>(pProfile + 0x84) != 0;
            }
        }
        return true;
    }

    // =========================================================================
    // Native IFeedback Structures & Engine Data Types
    // =========================================================================
    struct CollisionInfo {
        float       position[3];
        void*       objASurface;
        float       normal[3];
        uint32_t    flags;
        float       closingVel[3];
        float       force;
        float       armA[3];
        void*       objA;
        float       armB[3];
        void*       objB;
        float       objAVel[3];
        float       impulseA;
        float       objBVel[3];
        float       impulseB;
        float       slidingVel[3];
        void*       objBSurface;
    };

    struct PulseEffect {
        float     peak = 0.0f;
        ULONGLONG startMs = 0;
        DWORD     durationMs = 0;

        void Trigger(float strength, DWORD durMs) {
            float cur = Sample(GetTickCount64());
            if (strength >= cur) {
                peak = strength;
                startMs = GetTickCount64();
                durationMs = durMs;
            }
        }

        float Sample(ULONGLONG now) const {
            if (peak <= 0.0f || durationMs == 0) return 0.0f;
            ULONGLONG elapsed = now - startMs;
            if (elapsed >= durationMs) return 0.0f;
            float t = 1.0f - (static_cast<float>(elapsed) / static_cast<float>(durationMs));
            return peak * t;
        }
    };

    struct FeedbackState {
        std::mutex mutex;
        // Per-tick accumulators (reset in BeginUpdate, consumed in EndUpdate)
        float surfaceVal   = 0.0f;
        float slipVal      = 0.0f;
        float skidVal      = 0.0f;
        float rpmNorm      = 0.0f;
        float nosVal       = 0.0f;
        bool  blownEngine  = false;
        bool  wasShifting  = false;
        int   lastGear     = -1;

        // Timed pulses
        PulseEffect collisionPulse;
        PulseEffect landingPulse;
        PulseEffect shiftPulse;
        float       scrapeVal = 0.0f;

        // Current output tracking
        double    curLeftBody    = 0.0;
        double    curRightBody   = 0.0;
        double    curLeftTrig    = 0.0;
        double    curRightTrig   = 0.0;
        ULONGLONG lastTickMs     = 0;
    };

    inline FeedbackState     s_Fb;
    inline std::thread       s_WatchdogThread;
    inline std::atomic<bool> s_WatchdogStop{ false };

    inline float Clamp01(float v) {
        if (v <= 0.0f) return 0.0f;
        if (v >= 1.0f) return 1.0f;
        return v;
    }

    inline float Vec3Length(const float v[3]) {
        return std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    }

    inline uint8_t ReadSurfaceIntensity(const void* pSurfaceAttrib) {
        if (!pSurfaceAttrib) return 0;
        const uint8_t* mLayoutPtr = *reinterpret_cast<const uint8_t* const*>(reinterpret_cast<uintptr_t>(pSurfaceAttrib) + 8);
        if (!mLayoutPtr) return 0;
        return mLayoutPtr[250]; // SimSurface::WheelEffectIntensity
    }

    inline void ApplyMotors(float leftBody, float rightBody, float leftTrig, float rightTrig) {
        if (!IsRumbleEnabledInProfile()) {
            s_Fb.curLeftBody  = 0.0;
            s_Fb.curRightBody = 0.0;
            s_Fb.curLeftTrig  = 0.0;
            s_Fb.curRightTrig = 0.0;
            SendVibrationAll(0.0, 0.0, 0.0, 0.0);
            return;
        }

        HWND hGame = *reinterpret_cast<HWND*>(ADDR_HWND);
        if (hGame && GetForegroundWindow() != hGame) {
            s_Fb.curLeftBody  = 0.0;
            s_Fb.curRightBody = 0.0;
            s_Fb.curLeftTrig  = 0.0;
            s_Fb.curRightTrig = 0.0;
            SendVibrationAll(0.0, 0.0, 0.0, 0.0);
            return;
        }

        float lb = Clamp01(leftBody  * Config::Intensity * Config::LeftMotorScale);
        float rb = Clamp01(rightBody * Config::Intensity * Config::RightMotorScale);
        float lt = Config::EnableTriggerMotors ? Clamp01(leftTrig  * Config::Intensity * Config::LeftTriggerScale) : 0.0f;
        float rt = Config::EnableTriggerMotors ? Clamp01(rightTrig * Config::Intensity * Config::RightTriggerScale) : 0.0f;

        if (Config::SwapMotors) {
            std::swap(lb, rb);
            std::swap(lt, rt);
        }

        s_Fb.curLeftBody  = static_cast<double>(lb);
        s_Fb.curRightBody = static_cast<double>(rb);
        s_Fb.curLeftTrig  = static_cast<double>(lt);
        s_Fb.curRightTrig = static_cast<double>(rt);

        SendVibrationAll(s_Fb.curLeftBody, s_Fb.curRightBody, s_Fb.curLeftTrig, s_Fb.curRightTrig);
    }

    // =========================================================================
    // Native IFeedback Vtable (0x008A7BD4) Callbacks
    // =========================================================================
    inline void __fastcall FB_StopAll(void*, void*) {
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        s_Fb.surfaceVal = 0.0f;
        s_Fb.slipVal = 0.0f;
        s_Fb.skidVal = 0.0f;
        s_Fb.rpmNorm = 0.0f;
        s_Fb.nosVal = 0.0f;
        s_Fb.scrapeVal = 0.0f;
        s_Fb.blownEngine = false;
        s_Fb.collisionPulse.peak = 0.0f;
        s_Fb.landingPulse.peak = 0.0f;
        s_Fb.shiftPulse.peak = 0.0f;
        s_Fb.curLeftBody = 0.0;
        s_Fb.curRightBody = 0.0;
        s_Fb.curLeftTrig = 0.0;
        s_Fb.curRightTrig = 0.0;
        SendVibrationAll(0.0, 0.0, 0.0, 0.0);
    }

    inline void __fastcall FB_BeginUpdate(void*, void*) {
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        s_Fb.surfaceVal = 0.0f;
        s_Fb.slipVal = 0.0f;
        s_Fb.skidVal = 0.0f;
        s_Fb.rpmNorm = 0.0f;
        s_Fb.nosVal = 0.0f;
        s_Fb.blownEngine = false;
        s_Fb.lastTickMs = GetTickCount64();
    }

    inline void __fastcall FB_PreUpdate(void*, void*) {
    }

    inline void __fastcall FB_UpdateWheelSurface(void*, void*, uint32_t, const void* pSurfaceAttrib, float speedMs) {
        if (!Config::EnableSurfaces) return;
        uint8_t intensity = ReadSurfaceIntensity(pSurfaceAttrib);
        if (intensity == 0) return;

        float speedKmh = std::fabs(speedMs) * 3.6f;
        if (speedKmh < Config::SurfaceMinSpeedKmh) return;

        float denom = (std::max)(1.0f, Config::SurfaceMaxSpeedKmh - Config::SurfaceMinSpeedKmh);
        float speedFactor = Clamp01((speedKmh - Config::SurfaceMinSpeedKmh) / denom);
        float surfNorm = Clamp01(static_cast<float>(intensity) / 255.0f);
        float val = surfNorm * speedFactor * Config::SurfaceStrength;

        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        s_Fb.surfaceVal = (std::max)(s_Fb.surfaceVal, val);
    }

    inline void __fastcall FB_UpdateWheelSlip(void*, void*, uint32_t, const void*, float slip) {
        if (!Config::EnableWheelSlip) return;
        float absSlip = std::fabs(slip);
        if (absSlip <= Config::SlipThreshold) return;

        float val = Clamp01((absSlip - Config::SlipThreshold) / (1.0f - Config::SlipThreshold)) * Config::SlipStrength;
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        s_Fb.slipVal = (std::max)(s_Fb.slipVal, val);
    }

    inline void __fastcall FB_UpdateWheelSkid(void*, void*, uint32_t, const void*, float skid) {
        if (!Config::EnableWheelSkid) return;
        float absSkid = std::fabs(skid);
        if (absSkid <= Config::SkidThreshold) return;

        float val = Clamp01((absSkid - Config::SkidThreshold) / (1.0f - Config::SkidThreshold)) * Config::SkidStrength;
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        s_Fb.skidVal = (std::max)(s_Fb.skidVal, val);
    }

    inline void __fastcall FB_UpdateEngine(void*, void*, float rpmNorm, int, int) {
        if (!Config::EnableEngineRPM) return;
        if (rpmNorm <= Config::EngineMinRpm) return;

        float val = Clamp01((rpmNorm - Config::EngineMinRpm) / (std::max)(0.05f, 1.0f - Config::EngineMinRpm)) * Config::EngineStrength;
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        s_Fb.rpmNorm = (std::max)(s_Fb.rpmNorm, val);
    }

    inline void __fastcall FB_UpdateGear(void*, void*, int gear) {
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        if (Config::EnableGearShifts && s_Fb.lastGear >= 0 && gear != s_Fb.lastGear && gear > 0) {
            s_Fb.shiftPulse.Trigger(Config::ShiftStrength, Config::ShiftDurationMs);
        }
        s_Fb.lastGear = gear;
    }

    inline void __fastcall FB_UpdateNOS(void*, void*, float nosAmount, int) {
        if (!Config::EnableNOS || nosAmount <= 0.0f) return;
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        s_Fb.nosVal = (std::max)(s_Fb.nosVal, Config::NosStrength);
    }

    inline void __fastcall FB_UpdateBlownEngine(void*, void*, uint32_t blown) {
        if (!Config::EnableBlownEngine) return;
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        if (blown & 0xFF) s_Fb.blownEngine = true;
    }

    inline void __fastcall FB_UpdateShifting(void*, void*, uint32_t shifting) {
        bool isShifting = (shifting & 0xFF) != 0;
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        if (Config::EnableGearShifts && isShifting && !s_Fb.wasShifting) {
            s_Fb.shiftPulse.Trigger(Config::ShiftStrength, Config::ShiftDurationMs);
        }
        s_Fb.wasShifting = isShifting;
    }

    inline void __fastcall FB_ReportCollision(void*, void*, const CollisionInfo* colInfo, uint32_t) {
        if (!colInfo) return;
        uint32_t type = colInfo->flags & 7u;
        bool isSliding = (colInfo->flags & 0x80u) != 0;

        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        if (isSliding) {
            if (!Config::EnableScrapes) return;
            float slideSpeedKmh = Vec3Length(colInfo->slidingVel) * 3.6f;
            float val = Clamp01(slideSpeedKmh / (std::max)(1.0f, Config::ScrapeMaxSpeedKmh)) * Config::ScrapeStrength;
            s_Fb.scrapeVal = (std::max)(s_Fb.scrapeVal, val);
            return;
        }

        // Compute closing speed along collision normal
        const float* n = colInfo->normal;
        const float* cv = colInfo->closingVel;
        float dv = std::fabs(cv[0] * n[0] + cv[1] * n[1] + cv[2] * n[2]);

        if (type == 3) { // Ground landing / bottoming out
            if (!Config::EnableLandings) return;
            float strength = Clamp01((dv - 1.5f) / 6.0f) * Config::LandingStrength;
            if (strength > 0.02f) {
                s_Fb.landingPulse.Trigger(strength, Config::LandingDurationMs);
            }
        }
        else { // Wall (2) or Car/Object (1)
            if (!Config::EnableCollisions) return;
            float strength = Clamp01((dv - 2.0f) / 25.0f) * Config::CollisionStrength;
            if (strength > 0.02f) {
                s_Fb.collisionPulse.Trigger(strength, Config::CollisionDurationMs);
            }
        }
    }

    inline void __fastcall FB_EndUpdate(void*, void*) {
        std::lock_guard<std::mutex> lock(s_Fb.mutex);
        ULONGLONG now = GetTickCount64();

        float col   = s_Fb.collisionPulse.Sample(now);
        float land  = s_Fb.landingPulse.Sample(now);
        float shift = s_Fb.shiftPulse.Sample(now);
        float blown = s_Fb.blownEngine ? Config::BlownStrength : 0.0f;

        // 1. Left Body Motor (Heavy low-frequency): impacts, landings, surface texture, blown engine
        float leftBody = (std::max)({ col, land, s_Fb.surfaceVal, blown });

        // 2. Right Body Motor (Light high-frequency): scrapes, tire slip/skid, NOS, shift kick, RPM
        float rightBody = (std::max)({
            col * 0.65f,
            land * 0.50f,
            s_Fb.scrapeVal,
            s_Fb.slipVal,
            s_Fb.skidVal * 0.60f,
            s_Fb.nosVal,
            shift,
            s_Fb.rpmNorm
        });

        // 3. Left Trigger Motor (Braking / Landing / Front axle shock)
        float leftTrig = land * 0.70f;

        // 4. Right Trigger Motor (Acceleration / Wheelspin / Burnout / NOS)
        float rightTrig = (std::max)({ s_Fb.skidVal, s_Fb.nosVal * 0.85f });

        // Decay scrape
        s_Fb.scrapeVal *= 0.5f;
        if (s_Fb.scrapeVal < 0.01f) s_Fb.scrapeVal = 0.0f;

        ApplyMotors(leftBody, rightBody, leftTrig, rightTrig);
    }

    inline void StartWatchdog() {
        if (s_WatchdogThread.joinable()) return;
        s_WatchdogStop = false;
        s_WatchdogThread = std::thread([] {
            while (!s_WatchdogStop) {
                Sleep(450);
                if (s_WatchdogStop) break;
                std::lock_guard<std::mutex> lock(s_Fb.mutex);
                if (s_Fb.curLeftBody == 0.0 && s_Fb.curRightBody == 0.0 &&
                    s_Fb.curLeftTrig == 0.0 && s_Fb.curRightTrig == 0.0) continue;

                ULONGLONG now = GetTickCount64();
                HWND hGame = *reinterpret_cast<HWND*>(ADDR_HWND);
                bool lostFocus = (hGame && GetForegroundWindow() != hGame);
                bool stale = (now - s_Fb.lastTickMs) > 600;

                if (lostFocus || stale || !IsRumbleEnabledInProfile()) {
                    s_Fb.curLeftBody  = 0.0;
                    s_Fb.curRightBody = 0.0;
                    s_Fb.curLeftTrig  = 0.0;
                    s_Fb.curRightTrig = 0.0;
                    SendVibrationAll(0.0, 0.0, 0.0, 0.0);
                }
                else {
                    // Periodic refresh for wireless controllers
                    SendVibrationAll(s_Fb.curLeftBody, s_Fb.curRightBody, s_Fb.curLeftTrig, s_Fb.curRightTrig);
                }
            }
        });
        s_WatchdogThread.detach();
    }

    inline void Init() {
        if (!Config::Enabled) return;

        // 1. Start background watchdog
        StartWatchdog();

        // 2. Bypass profile rumble checks in native collision handler
        MemoryTools::MakeNOP(ADDR_ONCOLLISION_RUMBLE_JZ, 2);

        // 3. Patch native IFeedback vtable (0x008A7BD4) slots 1..14 directly
        void** vtbl = reinterpret_cast<void**>(ADDR_IFEEDBACK_VTBL);
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[1]),  reinterpret_cast<void*>(&FB_StopAll));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[2]),  reinterpret_cast<void*>(&FB_BeginUpdate));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[3]),  reinterpret_cast<void*>(&FB_StopAll));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[4]),  reinterpret_cast<void*>(&FB_PreUpdate));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[5]),  reinterpret_cast<void*>(&FB_EndUpdate));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[6]),  reinterpret_cast<void*>(&FB_UpdateWheelSurface));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[7]),  reinterpret_cast<void*>(&FB_UpdateWheelSlip));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[8]),  reinterpret_cast<void*>(&FB_UpdateWheelSkid));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[9]),  reinterpret_cast<void*>(&FB_UpdateEngine));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[10]), reinterpret_cast<void*>(&FB_UpdateGear));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[11]), reinterpret_cast<void*>(&FB_UpdateNOS));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[12]), reinterpret_cast<void*>(&FB_UpdateBlownEngine));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[13]), reinterpret_cast<void*>(&FB_UpdateShifting));
        MemoryTools::Write<void*>(reinterpret_cast<uintptr_t>(&vtbl[14]), reinterpret_cast<void*>(&FB_ReportCollision));
    }
}

#endif // NFSMW_CONTROLLERRUMBLE_H
