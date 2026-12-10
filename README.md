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

```mermaid
flowchart TD
    Start(["Power On / Reset"]) --> Setup["setup(): Serial 9600, lcdSetup(), motorStop(), delay 1200ms"]
    Setup --> InitPins["Configure Buttons (D2, D6, D13 INPUT_PULLUP) & Alert LED (D5 LOW)"]
    InitPins --> InitModules["tcsSetup() & servoSetup() (All Servos -> 10 deg HOME)"]
    InitModules --> LoopStart(["loop() Start"])

    LoopStart --> BtnStop{"BTN_FORCE_STOP (D6) pressed?"}
    BtnStop -- Yes --> DoForceStop["forceStop(): forceStopped = true, motorBrake()"]
    BtnStop -- No --> BtnResume{"BTN_RESUME (D2) pressed?"}
    DoForceStop --> BtnResume

    BtnResume -- Yes --> IsReady{"sysStatus == STATUS_READY?"}
    IsReady -- Yes --> StartSys["Set STATUS_RUNNING, servoStart(), requestMotorRun()"]
    IsReady -- No --> WasStopped{"forceStopped == true?"}
    WasStopped -- Yes --> ClearStop["forceStopped = false; if OBSTACLE -> STATUS_RUNNING & COLOR_NONE"]
    WasStopped -- No --> BtnReset
    StartSys --> BtnReset
    ClearStop --> BtnReset
    BtnResume -- No --> BtnReset{"PIN_BTN_RESET (D13) pressed?"}

    BtnReset -- Yes --> DoReset["resetCounts(): R = G = B = 0"]
    BtnReset -- No --> MotorLcd
    DoReset --> MotorLcd["motorUpdate() & lcdUpdate() (refresh every 250ms)"]

    MotorLcd --> ActiveCheck{"!forceStopped && sysStatus != READY?"}
    ActiveCheck -- No --> ObstacleCheck
    ActiveCheck -- Yes --> ServoActive{"activeServoColor != NONE?"}

    ServoActive -- Yes --> HoldElapsed{"millis() - startTime >= 1500ms?"}
    HoldElapsed -- Yes --> ServoHome["Return active servo -> 10 deg HOME, activeServoColor = NONE"]
    HoldElapsed -- No --> NewColorWhileActive{"detectedColor != NONE?"}
    NewColorWhileActive -- Yes --> SetObstacle["Set STATUS_OBSTACLE"]
    NewColorWhileActive -- No --> TcsCheck

    ServoActive -- No --> ColorDetected{"detectedColor is R / G / B?"}
    ColorDetected -- Yes --> ActivateServo["Move matching servo -> 85 deg, increment count, start 1500ms timer, clear detectedColor"]
    ColorDetected -- No --> TcsCheck

    ServoHome --> TcsCheck
    SetObstacle --> TcsCheck
    ActivateServo --> TcsCheck

    TcsCheck{"detectedColor == NONE?"}
    TcsCheck -- No --> ObstacleCheck
    TcsCheck -- Yes --> ReadTCS["tcsUpdate(): Read R, G, B pulses via tcsRead()"]
    ReadTCS --> SensorZero{"Any pulse == 0?"}
    SensorZero -- Yes --> FailInc["failCount++ (if >= 5 -> STATUS_SENSOR_ERR & requestMotorStop)"]
    SensorZero -- No --> Calibrate["failCount = 0; map raw pulses to 0..255"]
    Calibrate --> EmptyBelt{"All channels < 50?"}
    EmptyBelt -- Yes --> ObstacleCheck
    EmptyBelt -- No --> ClassifyColor["Set detectedColor to dominant channel (RED / GREEN / BLUE)"]
    FailInc --> ObstacleCheck
    ClassifyColor --> ObstacleCheck

    ObstacleCheck{"sysStatus == STATUS_OBSTACLE && !forceStopped?"}
    ObstacleCheck -- Yes --> Emergency["forceStop() (motorBrake) & blink Alert LED (D5) 2x 500ms"]
    ObstacleCheck -- No --> LoopStart
    Emergency --> LoopStart
```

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
