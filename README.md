# ADTi 26S V3 Mapping Camera

The ADTi 26S V3 is a 26 MP APS-C camera for drone mapping. It supports external triggering and can write positioning data to photo EXIF metadata.

## Highlights

- **Image capture** — Sony IMX571 sensor, mechanical shutter and fixed-focus lens options.
- **Flight controller integration** — Trigger photos via PWM, GPIO or MAVLink. Use Pixhawk positioning data for direct geotagging.
- **Camera control** — Adjust capture settings in QGroundControl.
- **Video output** — H.264 and HDMI output for monitoring.

## Documentation

| Task | Resource |
| --- | --- |
| Compare lens options and check power requirements | [Camera specifications](specifications/adti-26s-v3-specifications.md) |
| Set up and operate the camera | [User manual v1.0 (PDF)](guides/adti-26s-v3-user-manual-v1.0.pdf) |
| Check mounting dimensions and clearance | [Dimensional drawing (PDF)](hardware/adti-26s-v3-dimensions.pdf) |

## First capture

1. Check the camera model and lens against the specifications. Confirm mounting clearance with the dimensional drawing.
2. Follow the user manual to connect power and configure the trigger method for your flight controller.
3. Take a test photo on the ground. Confirm that the image is saved. If geotagging is enabled, compare the EXIF coordinates with the known test location.

## Software and development

- [Camera Assistant for Windows x64](software/README.md) — Identify the desktop package and its network configuration.
- [USB camera SDK](sdk/README.md) — Review the source layout, build the examples and select a toolchain.

Check **Releases → Assets** for available packages. The repository source archive contains documentation only.

[Documentation history](CHANGELOG.md)
