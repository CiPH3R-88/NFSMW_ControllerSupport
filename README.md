# NFSMW_ControllerSupport ![Latest Release Downloads](https://img.shields.io/github/downloads/CiPH3R-88/NFSMW_ControllerSupport/latest/total)

A lightweight, modern standalone controller plugin for **Need for Speed: Most Wanted (2005) v1.3**, built from the ground up with clean C++ and reverse engineering in IDA Pro.

Adds full native gamepad support, high-resolution Xbox and PlayStation button glyphs, console-accurate menu navigation, deadzone filtering, in-game options menu integration, and seamless hotplugging.

---

## Features

### 🎮 Dynamic Controller Icons & Glyphs

- **Xbox & PlayStation Layouts:** Injects authentic high-resolution button icons for Xbox (A, B, X, Y, LB, RB, LT, RT, D-pad, Start, Back) and PlayStation (Cross, Circle, Square, Triangle, L1, R1, L2, R2, D-pad, Start, Select).
- **Hardware Auto-Detection:** Automatically detects connected gamepads via USB/Bluetooth Vendor ID (`0x045E` = Microsoft Xbox, `0x054C` = Sony PlayStation) with optional manual override in the INI.
- **Dynamic Input Switching:** Automatically switches between Controller and Keyboard prompts on the fly the moment you press a button or move the mouse/keyboard.
- **High-Resolution Textures:** Button assets are packaged into a standalone `.bin` (TPK format) and injected directly into the game's FEng UI engine.

### 🧭 Console-Accurate Menu Navigation

- **Console Layout:** Restores authentic console controls across all menus (A / Cross = Accept, B / Circle = Back, Y / Triangle = Secondary).
- **Full Menu Button Actions:**
  - **X / Square:** Toggle Basic/Advanced tab in Video Options, Clear keybind in Controls Options, "Max Performance" quick upgrade in Performance Shops, and View Tutorial in Custom Race.
  - **Start / Menu / Options:** Advance past the Splash Screen, pause the game during races, and toggle "View Cart" open/close in car lots and performance shops.
  - **Back / View / Share:** Trigger vehicle Showcase in customization menus.
  - **Stick Click (`LSB + RSB` / `L3 + R3`):** Pressing Left Stick + Right Stick simultaneously in the FrontEnd triggers the Quit Game confirmation prompt.

### 📳 Enhanced Rumble & Force Feedback _(Work in Progress)_

- **Multi-Backend Support:** Supports **Windows.Gaming.Input (WGI)** (including Xbox One/Series impulse trigger motors), **XInput** (Xbox 360 & virtual controllers), and native **Sony HID** (USB/Bluetooth DualShock 4, DualSense).
- **Rich Telemetry Effects:** Dynamic vibration for wall/car collisions, jump landings, wall/car scrapes, road surfaces, lateral tire slip/drifting, burnout/wheelspin/lockup, NOS, gear shifts, blown engines, spike strips, and optional high-RPM engine feedback.
- **Per-Effect Configuration:** Every rumble effect can be toggled individually in `NFSMW_ControllerSupport.ini` under `[RUMBLE]`.

### ⚙️ Controls Menu & Dual-Profile Persistence

- **Friendly Button Names:** Replaces generic DirectInput numbers (`" 1"`, `" 2"`, `" 3"`, `" 4"`) with clean controller button names (`"A"`, `"B"`, `"X"`, `"Y"`, `"LB"`, `"RB"`, etc. or PlayStation equivalents) directly inside the in-game **Options &rarr; Controls** screen.
- **Independent Xbox & PlayStation Profiles:** Automatically saves and restores separate Xbox and PlayStation binding profiles in `NFSMW_ControllerBinds.dat` (respecting `NFSMW_WideScreenMode.ini` custom user-files directories and migrating legacy binding files automatically), while preserving **Reset to Defaults** per controller type.
- **100% Stable:** Preserves the game's internal input pipeline — no crashes, no disabled menus, and no custom external mapping tools needed.

### 🎯 Analog Deadzone & Calibration

- **Stick Deadzone Elimination:** Independently configurable percentage deadzones for both Left Stick and Right Stick (`LeftStickDeadzone`, `RightStickDeadzone`) to eliminate stick drift on worn controllers.
- **Trigger Resting Filter:** Applies a resting filter on analog triggers (LT / RT / L2 / R2) to prevent digital actions from misfiring accidentally.

### 🕹️ In-Game Gameplay Options Toggle

- **Dynamic Menu Integration:** Appends a native **Controller** setting (`Off`, `Xbox`, `PlayStation`) directly into the in-game **Gameplay Options** screen when running in Auto mode (`ControllerSupport = 3`), allowing on-the-fly switching without editing INI files.

### 🔌 Hotplugging & Disconnect Handling

- **Event-Driven Plug-and-Play:** Connect, disconnect, or switch controllers at any time via Windows `WM_DEVICECHANGE` events without polling stutters.
- **In-Race Disconnect Prompt:** Displays the native `ControllerUnplugged` prompt if your active gamepad disconnects during a race — reconnect and press **Start / Options** to resume, or press **Enter** to continue with keyboard.
- **Simultaneous Input:** Blended input handling ensures keyboard and `Esc` pause functions remain responsive even while a gamepad is in active use.

---

## Installation

1. Copy `NFSMW_ControllerSupport.asi` and `NFSMW_ControllerSupport.ini` into your game's `scripts/` folder, and copy `NFSMW_ControllerSupport.bin` into your game's `GLOBAL/` folder (requires an ASI Loader - [`dinput8.dll`](https://github.com/ThirteenAG/Ultimate-ASI-Loader/releases)).
2. Configure settings inside `NFSMW_ControllerSupport.ini` to your preference.

> [!NOTE]
> `NFSMW_ControllerSupport.bin` must be placed in your game's `GLOBAL/` folder to load the button icons.

---

## Configuration Overview

All options can be configured in `scripts/NFSMW_ControllerSupport.ini`:

### `[CONTROLLER]`

| Setting              | Default | Description                                                                                                        |
| :------------------- | :------ | :----------------------------------------------------------------------------------------------------------------- |
| `ControllerSupport`  | `3`     | `0` = Off (Keyboard only) \| `1` = Force Xbox \| `2` = Force PlayStation \| `3` = Auto-detect connected controller |
| `LeftStickDeadzone`  | `30.0`  | Deadzone percentage for the left analog stick (e.g. `30.0` = 30%)                                                  |
| `RightStickDeadzone` | `10.0`  | Deadzone percentage for the right analog stick (e.g. `10.0` = 10%)                                                 |

### `[RUMBLE]`

| Setting               | Default | Description                                       |
| :-------------------- | :------ | :------------------------------------------------ |
| `EnableRumble`        | `1`     | Master switch for vibration (`0` = Off, `1` = On) |
| `EnableCollisions`    | `1`     | Wall, car, and world object impacts               |
| `EnableLandings`      | `1`     | Jump landings and bottoming out                   |
| `EnableScrapes`       | `1`     | Wall and car grinding scrapes                     |
| `EnableSurfaces`      | `1`     | Road surfaces (grass, gravel, cobble, etc.)       |
| `EnableWheelSlip`     | `1`     | Lateral tire slip and drifting                    |
| `EnableWheelSkid`     | `1`     | Burnout, launch wheelspin, and brake lockup       |
| `EnableNOS`           | `1`     | Nitrous boost vibration                           |
| `EnableGearShifts`    | `1`     | Gear shift kick                                   |
| `EnableEngineRPM`     | `0`     | High-RPM engine vibration                         |
| `EnableBlownEngine`   | `1`     | Blown engine and spike strip vibration            |
| `EnableTriggerMotors` | `1`     | Xbox impulse trigger motors                       |
| `SwapMotors`          | `0`     | Swap left and right vibration motors              |

---

## Mod Compatibility

- Fully compatible with [**NFSMW_WideScreenMode**](https://github.com/CiPH3R-88/NFSMW_WideScreenMode) out of the box and other script mods.

---

## Credits

- **nlg** — Providing the IDA Pro database for NFS Most Wanted.
- **Xan** — Referred to XtendedInput Plugin.
- **ThirteenAG** — Referred to for initial research on DirectInput hooks and texture injection.
