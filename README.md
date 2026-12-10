# Automatic Conveyor Belt System

## Table of Contents

- [Getting Started](#getting-started)
- [Installation and Setup](#installation-and-setup)
- [Project Rules](#project-rules)
- [Contribution Rules (Before Push)](#contribution-rules-before-push)
- [System Flowchart](#system-flowchart)
- [Project Tree](#project-tree)
- [Hardware Implementation](#hardware-implementation)

---

## Getting Started

Follow these steps to understand how the codebase works:

1. **Understand the Design (`docs/`):**
   Review the design documents and schematics in `docs/` to see the overall system architecture and hardware layout.
2. **Check the Pins and Settings (`code/01_Config.h`):**
   Read the `#define` constants and shared variables to see which Arduino pins connect to each component and what the default speeds/timings are.
3. **Trace `setup()` (`code/code.ino`):**
4. **Follow `loop()` (`code/code.ino`):**
   Read `loop()` from top to bottom—this is the main cycle that runs repeatedly:
   - Checks the Stop and Resume buttons.
   - Updates the motor state.
   - Refreshes the LCD when something changes.

---

## Installation and Setup

This project is compatible with both **Arduino IDE** and **PlatformIO**

### Prerequisites

Install all external libraries listed in `requirements.txt` before building (for Arduino IDE users only).

### Option 1: Arduino IDE

1. Install the **Arduino IDE**.
2. Open **Sketch → Include Library → Manage Libraries…** and install each library listed in `requirements.txt`.
3. Open `ColorSorter.ino` in the Arduino IDE.
4. Select **Board:** `Arduino Uno` and your connected **COM Port**.
5. Click **Upload**.

### Option 2: PlatformIO (VS Code)

1. Install **VS Code** and the **PlatformIO IDE** extension.
2. Open the project root folder (`automatic_conveyor_belt_machines_project`) in VS Code.
3. Ensure the libraries listed in `requirements.txt` are installed (or listed under `lib_deps` in `platformio.ini`).
4. Connect your Arduino Uno and run **PlatformIO: Build** and **PlatformIO: Upload** (or run `pio run -t upload` in the terminal).

---

## Project Rules

1. **Single Configuration File (code/01_Config.h):** All pin definitions, hardware constants, and system settings must live in **one file**, never scatter pin numbers across multiple files.
2. **External Libraries in `requirements.txt` and `platformio.ini`:** All third-party library names must be documented in `requirements.txt` (for Arduino IDE) and added to `lib_deps` in `platformio.ini` (for PlatformIO) **or this would break the whole project for other contributors**.
3. **Cross-IDE Compatibility:** Keep the project compatible with both **PlatformIO** and **Arduino IDE** with minimal installation steps.

---

## Contribution Rules (Before Push)

1. **Use a feature branch:** Do your work on your own branch rather than pushing untested changes directly to `main`.
2. **Verify build & hardware testing:** Test and confirm there are **zero errors** on **all three** before pushing: **Arduino IDE**, **PlatformIO**, and the **actual hardware**.
3. **Follow the single-config rule (`code/01_Config.h`):** Make sure no pins or shared settings were hardcoded in other files and no pin numbers conflict.
4. **Sync external libraries:** If you added a new third-party library, add it to both `requirements.txt` and `lib_deps` in `platformio.ini`.

---

## System Flowchart

See [docs/system_flowchart.md](docs/system_flowchart.md) for the standalone diagram file.

---

## Project Tree

```text
automatic_conveyor_belt_machines_project/
├── code/
│   ├── 01_Config.h        # Pins, settings, and shared configuration
│   ├── 02_LCD_Display.h   # 16x2 I2C LCD rendering and refresh logic
│   ├── 03_Motor.h         # L293D DC motor control logic
│   └── code.ino           # Main Arduino sketch (setup, loop, button handling)
├── docs/                  # Design documents and schematics
├── include/               # PlatformIO header directory
├── lib/                   # PlatformIO local libraries directory
├── test/                  # PlatformIO unit test directory
├── platformio.ini         # PlatformIO board and framework configuration
├── README.md              # Project documentation
└── requirements.txt       # External library dependencies
```

---

## Hardware Implementation

<!-- To be documented -->
