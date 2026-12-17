# Arduino-Based Follow-Me Robot with Collision Warning and PWM Motor Control

An educational embedded control project using Arduino Uno, an ultrasonic sensor, two IR sensors and two L293D motor drivers. The robot selects forward motion, left/right turns or a stop command according to sensor inputs. A buzzer and LEDs indicate operating conditions, while UART serial output makes each control decision visible in Proteus.

**Validation:** Six operating modes demonstrated in Proteus simulation. This is a sensor-based follow-me prototype, not a road-vehicle autonomous driving system.

## Features

- Ultrasonic distance measurement using trigger and echo pulse timing
- Direction selection using two active-low IR sensor inputs
- Four DC motors driven through two L293D dual H-bridge drivers
- Distance-dependent forward PWM and fixed turning PWM
- Priority-based emergency stop and collision warning
- Wait and out-of-range stop modes
- Green movement LED, red stop LED and buzzer warning
- UART diagnostic output at 9600 baud

## System architecture

```mermaid
flowchart LR
    U["Ultrasonic sensor<br/>Target distance"] --> A["Arduino Uno<br/>Distance and direction logic"]
    L["Left IR sensor"] --> A
    R["Right IR sensor"] --> A
    A -->|"Direction + shared PWM"| D["Two L293D drivers"]
    D --> M["Four DC motors"]
    A --> W["LEDs and buzzer"]
    A -->|"UART TX"| T["Proteus Virtual Terminal"]
```

## Circuit diagram

![Proteus circuit](results/circuit_diagram.webp)

## Components and pin configuration

| Component / signal | Arduino connection | Purpose |
|---|---|---|
| Left IR output | A0 | Detect left-side target |
| Ultrasonic echo | A1 | Measure echo duration |
| Ultrasonic trigger | A2 | Start distance measurement |
| Right IR output | A3 | Detect right-side target |
| U1 motor inputs | D8, D9, D10, D11 | Left-side motor direction |
| U2 motor inputs | D2, D3, D4, D5 | Right-side motor direction |
| L293D enable inputs | D6 (PWM) | Common motor drive duty cycle |
| Buzzer | D7 | Close-distance warning |
| Red LED | D12 | Stop indication |
| Green LED | D13 | Movement indication |
| Virtual Terminal RXD | D1 (TX) | UART diagnostics |

The schematic uses 5 V logic supplies, a 12 V motor supply, common ground and two 330-ohm LED resistors. The potentiometer and LogicState inputs emulate sensor conditions in Proteus.

## Control logic

The controller measures distance, reads the two IR inputs, selects one action and then updates the outputs. The following thresholds are prototype settings, not automotive safety standards.

| Priority | Condition | Action | PWM |
|---:|---|---|---:|
| 1 | No valid echo | Stop (NO ECHO) | 0 |
| 2 | Distance < 10 cm | Emergency stop and buzzer | 0 |
| 3 | 10–19 cm | Wait | 0 |
| 4 | Distance > 40 cm | Out of range | 0 |
| 5 | 20–40 cm, L=0 and R=1 | Turn left | 180 |
| 6 | 20–40 cm, L=1 and R=0 | Turn right | 180 |
| 7 | 20–40 cm, equal IR readings | Move forward | 120–220 |

IR logic: 0 indicates detection; 1 indicates no detection. For forward motion, the forward PWM command is mapped from 120 at 20 cm to 220 at 40 cm. At 26 cm, PWM is 150 (about 58.8% duty cycle). Turning uses opposing left/right motor directions. Motor speed is commanded using PWM; actual speed is not measured by the firmware.

Distance conditions are checked first, so a close target stops the robot even if an IR sensor requests a turn.

## Simulation results

These observations are from the supplied Proteus screenshots.

| Scenario | Distance (cm) | L | R | PWM | Observed output | Result |
|---|---:|---:|---:|---:|---|---|
| Forward | 26 | 1 | 1 | 150 | FORWARD; green LED, all motors rotating | Pass |
| Left turn | 26 | 0 | 1 | 180 | TURN LEFT; opposing motor directions | Pass |
| Right turn | 26 | 1 | 0 | 180 | TURN RIGHT; opposing motor directions | Pass |
| Emergency stop | 4 | 1 | 0 | 0 | EMERGENCY STOP; red LED, motors 0.00 | Pass |
| Wait | 10 | 1 | 1 | 0 | WAIT; red LED, motors 0.00 | Pass |
| Out of range | 167 | 1 | 1 | 0 | OUT OF RANGE; red LED, motors 0.00 | Pass |

The emergency-stop buzzer was reported working in Proteus; sound is not captured by a still screenshot. No-echo behavior is part of the control design but is not included in the six photographed tests.

### Forward

![Forward mode](results/forward.png)

### Turn left and turn right

| Left | Right |
|---|---|
| ![Left turn](results/turn_left.webp) | ![Right turn](results/turn_right.png) |

### Stop modes

| Emergency stop | Wait |
|---|---|
| ![Emergency stop](results/emergency_stop.png) | ![Wait mode](results/wait_mode.png) |

![Out of range](results/out_of_range.png)

## Repository structure

```text
self_driving_bot/
├── firmware/
│   └── Follow_me_robot/
│       └── Follow_me_robot.ino
├── simulation/
│   └── follow_me_robot.pdsprj
├── results/
│   ├── circuit_diagram.webp
│   ├── forward.png
│   ├── turn_left.webp
│   ├── turn_right.png
│   ├── emergency_stop.png
│   ├── wait_mode.png
│   └── out_of_range.png
├── docs/
│   └── Follow_Me_Robot_Report.pdf
├── .gitignore
└── README.md
```

## How to run the simulation

**Tools:** Arduino IDE, Arduino AVR Boards (Uno), Proteus 8 with compatible Arduino Uno, IR and ultrasonic VSM models.

1. Open the sketch in Arduino IDE and select **Arduino Uno**.
2. Verify the code, then export the compiled binary via **Sketch > Export Compiled Binary**.
3. Open `simulation/follow_me_robot.pdsprj` in Proteus.
4. Open the Arduino Uno component properties and point **Program File** to the exported application HEX (without bootloader). The saved project contains a reference to the original build location; it must be updated after moving the files.
5. Ensure the Proteus sensor models and their required model HEX files are installed and accessible. The Arduino program HEX and the sensor-model HEX files are different.
6. Run the simulation. Adjust the ultrasonic TestPin potentiometer and IR LogicState inputs to reproduce the scenarios above. Open the Virtual Terminal at 9600 baud and compare the printed distance, IR values, PWM and action.

## Documentation

[Project report (PDF)](docs/Follow_Me_Robot_Report.pdf)

## Scope and future improvements

The project demonstrates GPIO, sensor interfacing, PWM, H-bridge control, conditional decision logic and UART debugging. It uses polling and open-loop motor control; it has no wheel encoders, closed-loop speed regulation, person identification, mapping or road-driving validation. Thresholds can be tuned for a physical prototype. Further tests should cover no echo, both IR sensors active and distance boundaries. Physical testing and motor-current checks would be necessary before real hardware use.

## Credits

Project implementation and Proteus test captures: Varsha Verma. The Arduino and sensor models visible in the circuit are credited to The Engineering Projects. Third-party Proteus model libraries are not included; obtain compatible models from their original providers subject to their terms.
