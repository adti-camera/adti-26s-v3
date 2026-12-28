# ADTi 26S V3 Mapping Camera

The ADTi 26S V3 is a 26 MP APS-C mapping camera module for UAV surveying.
It uses a Sony IMX571 back-illuminated sensor, a mechanical shutter and
fixed-focus mapping lenses, and is designed for orthophoto mapping, oblique
photography, LiDAR visible-light acquisition and gimbal payloads.

The camera can be triggered by PWM, GPIO or MAVLink. Connected to a
flight controller over the serial port, it receives time synchronization
and position data and writes them into photo EXIF metadata in real time,
so photos can be geotagged directly after flight.

## Highlights

- **Imaging** — Sony IMX571 APS-C sensor, 26.1 MP, mechanical shutter
  (rated for 500,000 actuations), JPEG stills and MP4 video.
- **Lenses** — Non-interchangeable fixed-focus options at 16 mm, 25 mm
  and 35 mm, f/5.6, low distortion, focus-free from survey distance to
  infinity.
- **Triggering** — PWM, GPIO and MAVLink trigger modes, switchable on
  the camera; shutter button for bench testing.
- **Geotagging** — Integrated POS/CTRL module: time synchronization and
  flight-controller position written to EXIF in real time, no external
  POS module required; PPK hot-shoe feedback output.
- **Control** — Shutter speed and ISO adjustable from QGroundControl
  over the MAVLink connection.
- **Video and data** — H.264 network streaming and Micro HDMI output;
  USB data sharing, dual data backup and customizable file names.
- **Integration** — 12–24 V DC input, aluminum housing, 165 g with lens.

## Documentation

| Task | Resource |
| --- | --- |
| Compare lens options and check electrical data | [Camera specifications](specifications/adti-26s-v3-specifications.md) |
| Install and operate the camera | [User manual v1.0 (PDF)](guides/adti-26s-v3-user-manual-v1.0.pdf) |
| Check mounting dimensions and clearance | [Dimensional drawing (PDF)](hardware/adti-26s-v3-dimensions.pdf) |
| Connect to ArduPilot / PX4 and set trigger parameters | [Flight controller connection guide](guides/flight-controller-connection.md) |
| Set camera parameters and view video in QGroundControl | [QGroundControl guide](guides/qgroundcontrol.md) |
| Configure trigger parameters in Mission Planner | [Mission Planner guide](guides/mission-planner.md) |
| Download firmware and flash / upgrade the camera | [Firmware](firmware/README.md) |

## Software and development

- [Camera Assistant for Windows x64](software/README.md) — Desktop
  software for camera connection, network configuration and parameter
  adjustment.
- [USB camera SDK](sdk/README.md) — Headers, platform libraries,
  examples and toolchains for integrating the camera into your own
  system.

The SDK is included in this repository under `sdk/`. Firmware downloads
are published under **Releases**; see [Firmware](firmware/README.md) for
flashing instructions and protocol notes. ADTi Camera Assistant is
downloaded from the official ADTi website (see
[Software](software/README.md)).

## Power warning

Power the camera from a clean 12–24 V DC supply. Never exceed 24 V.
Avoid noisy, unregulated wall AC-DC adapters; use a low-noise supply
or the aircraft power system.

## Official quick start guide

The product page with engineering drawings, wiring photos and setup
screenshots is maintained on the ADTi website:
[26S V3 Surveyor Lite Quick Start Guide](https://www.adti.camera/tools/docs/adti-cameras/adti-26mp-26s-v3-surveyor-lite-mapping-cameras-quick-start-guide)

## First capture

1. Check the camera model and lens against the specifications. Confirm
   mounting clearance with the dimensional drawing.
2. Connect power (12–24 V DC) and the trigger or serial cable for your
   flight controller, following the
   [connection guide](guides/flight-controller-connection.md).
3. Take a test photo on the ground. Confirm that the image is saved to
   the SD card. If geotagging is enabled, compare the EXIF coordinates
   with the known test location.

[Documentation history](CHANGELOG.md)
