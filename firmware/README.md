# ADTi 26S V3 Firmware

Firmware releases, flashing (upgrade) instructions, and protocol notes for
the ADTi 26S V3 mapping camera.

## Current firmware

| Version | File | Download | Notes |
|---|---|---|---|
| V1.0.1 | `26S_V3_V1.0.1.bin` | [26S V3 Firmware V1.0.1](../../releases/tag/firmware-v1.0.1) | Release notes to be confirmed by ADTi R&D. |

Flashing tool: **ADTi Camera Assistant** (Windows 64), downloaded from the
official ADTi website — see [Software](../software/README.md) and the
official quick start guide below.

> Only flash firmware that matches your camera model. Flashing firmware for
> a different model may stop the camera from working.

## How to flash / upgrade

The 26S V3 firmware is upgraded with **ADTi Camera Assistant** (Windows 64)
over a USB 3.0 connection:

1. Insert a TF card in the camera and connect the camera to the PC with a
   USB 3.0 cable. If the camera is not detected, try a USB hub.
2. Power the camera from a clean 12–24 V DC supply (never above 24 V).
3. Open ADTi Camera Assistant and click **Connect**.
4. In the firmware update section, select the firmware file
   (`26S_V3_V1.0.1.bin`) saved on your computer.
5. Click to start the firmware update and wait for it to complete.
   Do not disconnect power or USB during the update.
6. Click **Rescan** (top right). When the new firmware version number is
   displayed, the update is finished.

Source: ADTi official 26S V3 quick start guide,
https://www.adti.camera/tools/docs/adti-cameras/adti-26mp-26s-v3-surveyor-lite-mapping-cameras-quick-start-guide

## Protocol notes

- **Trigger modes** — PWM, GPIO, or MAVLink. Use the trigger mode switch
  for PWM/GPIO; for MAVLink, connect the camera serial port to a flight
  controller serial port (for example SERIAL2).
- **MAVLink** — With the serial connection to the flight controller,
  geolocation data is written directly into image EXIF metadata in real
  time (built-in POS/CTRL module, no external module required). Camera
  parameters can be configured from QGroundControl or Mission Planner over
  MAVLink. See `../guides/flight-controller-connection.md`,
  `../guides/qgroundcontrol.md`, and `../guides/mission-planner.md`.
- **GPS protocol** — The 26S V3 GPS protocol document for direct image
  geotagging is linked from the official quick start guide above.
- **SDK** — USB camera SDK material is in `../sdk/`.
- **RTSP / network** — Factory default IP address is 192.168.144.144.
  Configure the RTSP video stream in QGroundControl or Mission Planner
  with this address. The IP address can be changed with ADTi Camera
  Assistant, or by editing the IP configuration file on the memory card
  and power-cycling the camera.

## Version history

| Version | Date | Changes |
|---|---|---|
| V1.0.1 | To be confirmed | To be confirmed by ADTi R&D. |
