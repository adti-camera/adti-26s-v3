# Using ADTi cameras with Mission Planner

[Documentation home](../README.md) ·
[Flight controller connection guide](flight-controller-connection.md) ·
[QGroundControl guide](qgroundcontrol.md)

Mission Planner is the ArduPilot ground station for Windows. Use it to
set the flight-controller trigger parameters for an ADTi camera, plan
survey missions with camera triggering, and review geotagged photos
after flight. This guide is generic for ADTi cameras; parameter
values are listed in the
[connection guide](flight-controller-connection.md).

## Connect to the flight controller

1. Connect the flight controller to the computer by USB or telemetry
   radio.
2. Open Mission Planner, select the correct COM port and baud rate
   (115200 for USB), and click **Connect**.

## Set trigger parameters

1. Open **CONFIG → Full Parameter List**.
2. Search for each parameter and set the values for your trigger
   method (PWM, GPIO relay or MAVLink serial) from the
   [connection guide](flight-controller-connection.md).
3. Click **Write Params**, then reboot the flight controller.
4. Bench-test one trigger and confirm the photo is saved before
   planning a mission.

Camera-related settings are also grouped under
**CONFIG → Optional Hardware → Camera Gimbal** in recent Mission
Planner versions; the full parameter list always shows every value.

## Plan a survey mission

1. Open **PLAN**, right-click the map and choose
   **Auto WP → Survey (Grid)**.
2. Draw the survey area and set altitude, overlap and camera
   parameters (sensor size, focal length and image size from the
   [specifications](../specifications/adti-26s-v3-specifications.md)).
3. Confirm the computed trigger distance keeps the time between
   photos above the camera's minimum exposure interval at your
   planned ground speed.
4. Click **Write WPs** to upload the mission, then read it back to
   verify.

With MAVLink triggering, position is written to photo EXIF in real
time. With PWM or GPIO triggering, use the hot-shoe feedback log or
PPK workflow for geotagging.

## After flight

- Copy photos from the SD card and check count against the mission
  plan.
- For MAVLink mode, spot-check EXIF coordinates against the flight
  path.
- Mission Planner's geotagging tool (**Ctrl+F → Geotag images**) can
  match photos to the flight log when EXIF position is not available.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| Parameters do not save | Connected with write access; click Write Params and reboot |
| Camera does not trigger | Trigger-mode switch on camera matches wiring; output channel function assigned |
| Triggering stops in mission | Trigger interval shorter than camera minimum exposure interval; SD card full or too slow |
| No position in EXIF | MAVLink serial streams enabled; GPS lock before triggering |
