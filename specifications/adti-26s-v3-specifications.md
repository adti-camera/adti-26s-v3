# ADTi 26S V3 specifications

[Documentation home](../README.md) · [User manual](../guides/adti-26s-v3-user-manual-v1.0.pdf) · [Dimensional drawing](../hardware/adti-26s-v3-dimensions.pdf)

## Imaging

| Parameter | Specification |
| --- | --- |
| Sensor | Sony IMX571, back-illuminated APS-C CMOS |
| Effective resolution | 26.1 MP |
| Sensor dimensions | 23.4 × 15.6 mm |
| Pixel pitch | Approximately 3.76 µm |
| Aspect ratio | 3:2 |
| Processor | Socionext Milbeaut |
| Shutter | Mechanical |
| Still image format | JPEG |
| Still image sizes (pixels) | 6192 × 4128, 4800 × 3200, 3680 × 2456, 2400 × 1600 |
| Video format | MP4 |
| Video modes | 1920 × 1080 at 60p (28 Mbps), 640 × 480 at 30p (3 Mbps) |
| Video outputs | H.264 and HDMI |

## Lens options

Each configuration uses a non-interchangeable fixed-focus lens with an aperture of f/5.6.

| Focal length | Field of view | Distortion |
| --- | --- | --- |
| 16 mm | 89° | < 0.01% |
| 25 mm | 59° | < 0.5% |
| 35 mm | 45° | < 0.02% |

## Integration

| Function | Details |
| --- | --- |
| Trigger inputs | PWM, GPIO, MAVLink |
| Camera settings | Shutter speed and ISO adjustment via QGroundControl |
| Positioning | Time synchronization and Pixhawk position data recorded in EXIF |
| PPK | Multi-interface hot shoe output |
| Data management | USB data sharing and customizable file names |

## Mechanical and electrical data

| Parameter | Specification |
| --- | --- |
| Camera dimensions | 58 × 58 × 23 mm |
| Weight with lens | 165 g |
| Housing | Aluminum |
| Input power | 12–24 V DC |
| Operating temperature | −10 to 40 °C |

Use the dimensional drawing for mechanical integration. Check lens clearance for the selected configuration.
