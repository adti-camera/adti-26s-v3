# Connecting ADTi cameras to ArduPilot and PX4

[Documentation home](../README.md) ·
[User manual (PDF)](adti-26s-v3-user-manual-v1.0.pdf) ·
[QGroundControl guide](qgroundcontrol.md) ·
[Mission Planner guide](mission-planner.md)

This guide applies to ADTi mapping cameras with PWM, GPIO and MAVLink
trigger inputs. Parameter values below are the factory-recommended
starting point; verify triggering on the bench before flight, and check
your camera manual for the pin definition of your model.

## Choose a trigger method

| Method | Wiring | Geotagging | Notes |
| --- | --- | --- | --- |
| PWM | Camera SHUTTER pin → one flight-controller PWM output | Hot-shoe feedback / PPK | Simplest wiring |
| GPIO (relay) | Camera SHUTTER pin → one flight-controller GPIO output | Hot-shoe feedback / PPK | Level-triggered |
| MAVLink serial | Camera UART ↔ flight-controller serial port (TX/RX crossed, common ground) | Position written to EXIF in real time | Also enables QGroundControl camera settings |

The camera has a trigger-mode switch: blue LED means PWM mode, green
LED means GPIO mode. Set the switch to the method you wired. MAVLink
mode needs no trigger pin connection; triggering and control both go
through the serial port.

Power the camera from a clean 12–24 V DC supply; never exceed 24 V
and avoid noisy, unregulated wall AC-DC adapters. Do not power it
from the flight controller's servo rail unless your power system is
rated for it.

## ArduPilot

Set parameters in Mission Planner (CONFIG → Full Parameter List) or
QGroundControl. The examples use output channel 13 (AUXOUT 5 on
Pixhawk-style boards); adjust the channel numbers to your wiring.

### PWM trigger

| Parameter | Value | Meaning |
| --- | --- | --- |
| `CAM1_TYPE` | 1 | Servo (PWM) trigger |
| `CAM1_DURATION` | 0.4 | Trigger pulse duration, seconds |
| `CAM1_SERVO_OFF` | 1200 | PWM value when not triggering |
| `CAM1_SERVO_ON` | 1850 | PWM value when triggering |
| `SERVO13_FUNCTION` | 10 | CameraTrigger on output 13 |

### GPIO (relay) trigger

| Parameter | Value | Meaning |
| --- | --- | --- |
| `CAM1_TYPE` | 2 | Relay trigger |
| `CAM1_DURATION` | 0.4 | Trigger pulse duration, seconds |
| `CAM1_RELAY_ON` | 0 | Relay state when triggering (low) |
| `SERVO13_FUNCTION` | -1 | Output 13 as GPIO |
| `RELAY5_FUNCTION` | 4 | Camera relay |
| `RELAY5_PIN` | 54 | AUXOUT 5 pin |

### MAVLink serial trigger

Connect the camera serial port to a flight-controller serial port
(example: SERIAL2). Photos then carry real-time position in EXIF.

| Parameter | Value | Meaning |
| --- | --- | --- |
| `SERIAL2_BAUD` | 115 | 115200 baud |
| `SERIAL2_PROTOCOL` | 2 | MAVLink 2 |
| `SR2_EXT_STAT` | 10 | Extended status stream, Hz |
| `SR2_EXTRA3` | 10 | Extra3 stream, Hz |

Optionally, trigger from a transmitter switch:
`RC9_OPTION` = 9 (Camera Trigger) uses RC channel 9.

## PX4

Configure triggering in QGroundControl under Vehicle Setup → Camera,
or set the parameters directly. Reboot the flight controller after
changing `TRIG_MODE` for the first time.

### PWM trigger

| Parameter | Value | Meaning |
| --- | --- | --- |
| `TRIG_MODE` | 1 or 4 | Time-based on command, or survey (mission) mode |
| `TRIG_INTERFACE` | 4 | Generic PWM interface |
| `TRIG_PWM_NEUTRAL` | 1200 | PWM value when not triggering |
| `TRIG_PWM_SHOOT` | 1850 | PWM value when triggering |
| `TRIG_ACT_TIME` | 400 | Trigger activation time, ms |

Assign the `Camera_Trigger` function to the FMU output wired to the
camera SHUTTER pin in the QGroundControl Actuators screen. Triggering
only works on FMU outputs, not on I/O-board outputs.

### GPIO trigger

| Parameter | Value | Meaning |
| --- | --- | --- |
| `TRIG_MODE` | 1 or 4 | Time-based on command, or survey mode |
| `TRIG_INTERFACE` | 1 | GPIO interface |
| `TRIG_POLARITY` | Match camera | Active-low for the factory GPIO mode |
| `TRIG_ACT_TIME` | 400 | Trigger activation time, ms |

### MAVLink trigger

Set `TRIG_INTERFACE` = 3 and connect the camera UART to a PX4 serial
port configured for MAVLink at 115200 baud. The flight controller
forwards camera commands over MAVLink; no trigger pin is used.

> PX4 parameter names and defaults can differ between firmware
> versions. Confirm them against the PX4 user guide for your version
> and bench-test before flight.

## Bench test

1. Power the camera and flight controller. Confirm the trigger-mode
   LED matches your wiring (blue PWM, green GPIO).
2. Trigger one photo from the ground station or transmitter switch.
3. Confirm the shutter actuates, the photo is saved to the SD card,
   and — for MAVLink mode — EXIF contains position and time.
4. Run an interval or distance trigger sequence and check that no
   frames are dropped at your planned survey interval. Keep the
   interval above the camera's minimum exposure interval.
