# ADTi Camera Assistant

[Documentation home](../README.md) · [Camera manual](../guides/adti-26s-v3-user-manual-v1.0.pdf)

The Windows x64 desktop package is distributed separately from the developer SDK. In **Releases → Assets**, look for `adti-26s-v3-camera-assistant-windows-x64.zip` and its SHA-256 checksum when available.

1. Verify the downloaded ZIP against the checksum published with the release.
2. Extract to a dedicated folder. Keep `ADTi Camera Assistant.exe`, `sg_customization.ini` and `IP Config.png` together.
3. Compare the camera network settings with the supplied configuration. Check that the board address is unique and reachable from the host. Back up any existing configuration before making changes.
4. Connect the camera according to the manual. Confirm the application detects the intended camera before changing settings.

If detection fails, check the connection and host network adapter first. The SDK uses a different INI file under the same name. Do not copy it into this folder.
