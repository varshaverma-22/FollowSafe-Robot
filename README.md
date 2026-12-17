# Arduino-Based Follow-Me Robot with Collision Warning and PWM Motor Control

A sensor-based embedded control prototype implemented using Arduino Uno and simulated in Proteus. The robot uses an ultrasonic sensor for distance measurement and two IR sensors for direction selection. Two L293D motor drivers control four DC motors using PWM, while LEDs, a buzzer and UART diagnostics indicate the operating mode.

**Tools:** Arduino IDE | Embedded C/C++ | Proteus 8

## Features

- Ultrasonic distance measurement and active-low IR sensor interfacing
- Four-motor H-bridge direction control and distance-based PWM
- Priority-based emergency stop, wait and out-of-range modes
- Buzzer warning, LED status indicators and UART monitoring at 9600 baud

## System architecture

```mermaid
flowchart LR
    U["Ultrasonic sensor"] --> A["Arduino Uno"]
    L["Left IR sensor"] --> A
    R["Right IR sensor"] --> A
    A -->|"Direction + PWM"| D["2 x L293D"]
    D --> M["4 DC motors"]
    A --> W["LEDs + buzzer"]
    A -->|"UART"| T["Virtual Terminal"]
```

## Circuit diagram

![Proteus circuit diagram](results/circuit_diagram.png)

## Pin configuration

| Signal | Arduino pin |
|---|---|
| Left IR / Right IR | A0 / A3 |
| Ultrasonic ECHO / TRIG | A1 / A2 |
| Left motor inputs | D8, D9, D10, D11 |
| Right motor inputs | D2, D3, D4, D5 |
| Common motor enable (PWM) | D6 |
| Buzzer | D7 |
| Red / Green LED | D12 / D13 |
| UART TX | D1 |

## Control logic

Distance conditions take priority over IR direction inputs. The following thresholds are settings chosen for this prototype.

| Priority | Condition | Action | PWM |
|---:|---|---|---:|
| 1 | No valid echo | Stop | 0 |
| 2 | Distance < 10 cm | Emergency stop + buzzer | 0 |
| 3 | 10–19 cm | Wait | 0 |
| 4 | Distance > 40 cm | Out of range | 0 |
| 5 | 20–40 cm, L=0, R=1 | Turn left | 180 |
| 6 | 20–40 cm, L=1, R=0 | Turn right | 180 |
| 7 | 20–40 cm, L=R | Forward | 120–220 |

The IR sensors use active-low logic (0 = detection). Forward PWM increases linearly from 120 at 20 cm to 220 at 40 cm. Direction changes use opposing left/right motor commands. PWM controls the drive duty cycle, not measured motor speed.

## Simulation results

Six operating modes were verified in Proteus using sensor test inputs and UART output.

| Test case | Distance (cm) | Left IR | Right IR | PWM | Observed mode |
|---|---:|---:|---:|---:|---|
| Forward | 26 | 1 | 1 | 150 | FORWARD |
| Left turn | 26 | 0 | 1 | 180 | TURN LEFT |
| Right turn | 26 | 1 | 0 | 180 | TURN RIGHT |
| Emergency stop | 4 | 1 | 0 | 0 | EMERGENCY STOP |
| Wait | 10 | 1 | 1 | 0 | WAIT |
| Out of range | 167 | 1 | 1 | 0 | OUT OF RANGE |

### 1. Forward

**26 cm | PWM 150 | Green LED ON**

![Forward mode](results/forward.png)

### 2. Turn Left

**26 cm | Left IR = 0 | PWM 180**

![Turn left](results/turn_left.png)

### 3. Turn Right

**26 cm | Right IR = 0 | PWM 180**

![Turn right](results/turn_right.png)

### 4. Emergency Stop

**4 cm | PWM 0 | Red LED ON | All motors stopped**

![Emergency stop](results/emergency_stop.png)

### 5. Wait Mode

**10 cm | PWM 0 | Red LED ON | All motors stopped**

![Wait mode](results/wait_mode.png)

### 6. Out of Range

**167 cm | PWM 0 | Red LED ON | All motors stopped**

![Out of range](results/out_of_range.png)

The buzzer was checked during emergency-stop simulation. No-echo handling is implemented in the firmware but is not included in the six captured test cases.

## Repository structure

```text
self_driving_bot/
├── firmware/
│   └── follow_me_robot/
│       └── follow_me_robot.ino
├── simulation/
│   └── follow_me_robot.pdsprj
├── results/
│   ├── circuit_diagram.png
│   ├── forward.png
│   ├── turn_left.png
│   ├── turn_right.png
│   ├── emergency_stop.png
│   ├── wait_mode.png
│   └── out_of_range.png
├── docs/
│   └── Follow_Me_Robot_Report.pdf
├── .gitignore
└── README.md
```

## How to run

1. Open the [Arduino sketch](firmware/follow_me_robot/follow_me_robot.ino) in Arduino IDE and select **Arduino Uno**.
2. Verify the sketch and use **Sketch > Export Compiled Binary**.
3. Open the [Proteus project](simulation/follow_me_robot.pdsprj).
4. Update the Arduino component's Program File to the exported application HEX (without bootloader).
5. Install compatible Proteus Arduino, IR and ultrasonic models and resolve the required sensor-model HEX paths.
6. Run the simulation, vary the ultrasonic potentiometer and IR LogicState inputs, and observe the Virtual Terminal at 9600 baud.

## Documentation

[Project Report (PDF)](docs/Follow_Me_Robot_Report.pdf)

## Scope

Verified in Proteus simulation. This prototype uses open-loop motor control and polling-based sensor readings; physical hardware performance and road-vehicle safety are not validated. Future improvements include sensor filtering, wheel encoders and additional boundary tests.

*Proteus sensor models: The Engineering Projects (third-party model libraries not included).*
