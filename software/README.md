# ADTi Camera Assistant

[Documentation home](../README.md) ·
[Camera manual](../guides/adti-26s-v3-user-manual-v1.0.pdf) ·
[USB camera SDK](../sdk/README.md)

Camera Assistant is the Windows desktop software for ADTi mapping
cameras. It connects to the camera over the network for device
detection, network configuration and camera parameter adjustment,
without a flight controller in between. This introduction is generic
for ADTi camera models; check your model manual for model-specific
settings.

Current version: **1.0.1** (Windows 64-bit). It supports the 26S V3,
26S V1, 45MAX V2 and 61MAX V2. It does not support the 26S V2 or
45MAX V1.

## What it does

- Detect ADTi cameras on the local network.
- View and change the camera network configuration (IP address and
  related settings).
- Adjust camera capture parameters from the desktop.
- Verify the connection and configuration before flight or SDK
  integration.
- View SD-card status, download images and format the card.
- Check MAVLink/RTSP communication with a simulated serial link.
- Update camera firmware and confirm the new version after rescan.

## Download

In **Releases → Assets**, look for the Camera Assistant package for
your model (for the 26S V3:
`adti-26s-v3-camera-assistant-windows-x64.zip`) and its SHA-256
checksum when available. The desktop package is distributed
separately from the developer SDK.

## Install and connect

1. Verify the downloaded ZIP against the checksum published with the
   release.
2. Extract to a dedicated folder. Keep `ADTi Camera Assistant.exe`,
   `sg_customization.ini` and `IP Config.png` together in the same
   folder.
3. Connect the camera to the computer with a USB 3.0 cable (not
   included in the standard package) and insert a TF/SD card. Power
   the camera from 12–24 V DC. If the software cannot connect, try
   a USB hub between camera and computer.
   For network configuration, connect the camera Ethernet port to
   the local network and put the computer on the same subnet; the
   factory default camera IP is `192.168.144.144` on current models.
4. Start Camera Assistant, click **Connect**, and confirm it detects
   the intended camera before changing any settings. After changing
   parameters, click **Apply** to save them.
5. Back up the existing configuration before making changes. After
   changing network settings, reconnect using the new address and
   confirm the camera is still reachable.

## Notes

- The SDK uses a different configuration file with the same name
  (`sg_customization.ini`). Do not copy the SDK file into the Camera
  Assistant folder, or the other way around.
- Keep each camera's board address unique on the network.
- If detection fails, check power, Ethernet link, subnet and host
  firewall first, then the configuration file contents.
