# Automatic Conveyor Belt System

## Table of Contents

- [Getting Started](#getting-started)
- [Installation and Setup](#installation-and-setup)
- [Project Rules](#project-rules)
- [Project Tree](#project-tree)
- [Hardware Implementation](#hardware-implementation)

---

## Getting Started

Follow these steps to understand how the codebase works:

1. **Understand the Design (`docs/`):**
   Review the design documents and schematics in `docs/` to see the overall system architecture and hardware layout.
2. **Check the Pins and Settings:**
   Read the `#define` constants and shared variables to see which Arduino pins connect to each component and what the default speeds/timings are.
3. **Trace `setup()` (`ColorSorter.ino`):**
4. **Follow `loop()` (`ColorSorter.ino`):**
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

1. **No `.h` Header Files:** Avoid using `.h` files to keep the codebase simple and reduce the learning curve.
2. **Single Configuration File:** All pin definitions, hardware constants, and system settings must live in **one file**, never scatter pin numbers across multiple files.
3. **External Libraries in `requirements.txt`:** All third-party library names must be documented in `requirements.txt`.
4. **Cross-IDE Compatibility:** Keep the project compatible with both **PlatformIO** and **Arduino IDE** with minimal installation steps.

---

## Project Tree

```text
automatic_conveyor_belt_machines_project/
├── ColorSorter.ino        # Main Arduino sketch (setup, loop, button handling)
├── Config.h               # Pins, settings, and shared configuration
├── LCD_Display.h          # 16x2 I2C LCD rendering and refresh logic
├── Motor.h                # L293D DC motor control logic
├── platformio.ini         # PlatformIO board and framework configuration
├── README.md              # Project documentation
├── include/               # PlatformIO header directory
├── lib/                   # PlatformIO local libraries directory
├── src/
│   └── main.cpp           # PlatformIO default source entry point
└── test/                  # PlatformIO unit test directory
```

---

## Hardware Implementation

<!-- To be documented -->
