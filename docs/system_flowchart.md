# System Flowchart

This flowchart illustrates the runtime control flow of the Automatic Conveyor Belt Color Sorting System (`code/code.ino` and its modules `01_Config.h`–`05_Servo.h`).

```mermaid
flowchart TD
    Start(["Power On / Reset"]) --> Setup["setup(): Serial 9600, lcdSetup(), motorStop(), delay 1200ms"]
    Setup --> InitPins["Configure Buttons (D2, D6, D13 INPUT_PULLUP) & Alert LED (D5 LOW)"]
    InitPins --> InitModules["tcsSetup() & servoSetup() (All Servos -> 10 deg HOME)"]
    InitModules --> LoopStart(["loop() Start"])

    %% Button Polling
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

    %% Servo Update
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

    %% TCS3200 Update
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

    %% Obstacle Emergency Check
    ObstacleCheck{"sysStatus == STATUS_OBSTACLE && !forceStopped?"}
    ObstacleCheck -- Yes --> Emergency["forceStop() (motorBrake) & blink Alert LED (D5) 2x 500ms"]
    ObstacleCheck -- No --> LoopStart
    Emergency --> LoopStart
```
