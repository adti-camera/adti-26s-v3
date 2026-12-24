# Using ADTi cameras with QGroundControl

[Documentation home](../README.md) ·
[Flight controller connection guide](flight-controller-connection.md) ·
[Mission Planner guide](mission-planner.md)

With the camera connected to the flight controller over the MAVLink
serial port, QGroundControl (QGC) can adjust camera parameters, take
single photos, show remaining storage and display the camera's RTSP
video stream. This guide is generic for ADTi cameras with MAVLink
support; menu names can vary slightly between QGC versions.

## Before you start

- Wire the camera UART to a flight-controller serial port and set the
  serial parameters as described in the
  [connection guide](flight-controller-connection.md).
- The first time QGC sees the camera it downloads the camera settings
  definition from the internet, so connect the ground-station computer
  to the internet for the first connection. Later connections use the
  cached definition.
- For video, connect the camera Ethernet port to the same network as
  the ground station. The factory default camera IP is
  `192.168.144.144`.

## Connect and open camera settings

1. Power the flight controller and camera.
2. Start QGroundControl and connect to the vehicle.
3. When the camera is detected, QGC shows the camera name and the
   remaining SD-card capacity on the right side of the Fly view.
4. Click the camera settings button to open the parameter menu. If
   the menu does not load, restart QGroundControl and reconnect.

## Adjust camera parameters

In the camera settings menu you can adjust, depending on model:

- Shutter speed (adjustable; factory default 1/1000 s)
- Maximum ISO (for example 200 / 400 / 640 / 800 / 1000 / 1600)
- Photo mode and related capture settings

Changes take effect on the camera immediately. Take a test photo
after changing settings and check exposure before flight.

## Take photos and check storage

- Use the single-photo button in the camera panel for a test shot.
- The panel shows the number of photos taken and the remaining
  storage capacity. Confirm enough capacity for the planned mission
  before takeoff.
- For survey missions, plan the trigger interval or distance in the
  mission and keep it above the camera's minimum exposure interval.

## View the RTSP video stream

1. Connect the camera Ethernet port to the ground-station network and
   confirm the computer can reach the camera IP
   (`192.168.144.144` by default).
2. In QGroundControl, open Application Settings → General → Video and
   select RTSP as the video source.
3. Enter the camera RTSP stream address for your model and confirm;
   the live view appears in the Fly view.

To change the camera IP, edit the configuration file supplied for
your model, copy it to the camera SD card and power the camera on;
the camera applies and saves the new configuration automatically.
Keep the ground station and camera on the same subnet afterwards.

## Troubleshooting

| Symptom | Check |
| --- | --- |
| Camera not shown in QGC | Serial wiring (TX/RX crossed, common ground), baud rate and MAVLink protocol on the flight-controller port |
| Settings menu does not load | Internet connection for the first download; restart QGC |
| No video | Ethernet link, camera IP reachable, RTSP address, same subnet |
| Photos missing position | MAVLink streams enabled on the serial port; GPS lock before triggering |
