# ADTi USB camera SDK
For the ZIP distribution, check **Releases → Assets** for `adti-26s-v3-usbcam-sdk-20251023.zip` and verify its SHA-256 checksum before extraction.

Keep the directory structure intact after extraction. The package identifier 20251023 comes from the supplied SDK folder.

| Path | Contents |
| --- | --- |
| `terminal/src/` | USB example sample_app.cpp and network example sample_network.cpp |
| `terminal/rules/` | Linux USB device rule for administrator review |
| `cmake/toolchain/` | Linux and Windows toolchain definitions |
| `third-party/libusbcam/include/usb_cam.h` | Camera API declarations |
| `third-party/libusbcam/` | Platform libraries, including separate armel_32 and armhf_32 builds |
| `third-party/libusb/` | libusb 1.0.23 source archive used by CMake |

## Build example for Linux x86-64

Start at the extracted SDK root with CMake 3.11 or later, GCC, G++, Make, pkg-config and a POSIX shell. The build uses the bundled libusb archive. Keep the third-party directory next to terminal.

```bash
mkdir -p build/linux-x64
cd build/linux-x64
cmake -DARCH=x86_64-gnu ../../terminal
cmake --build .
```

The build targets are `sample_app` and `sample_network`. Before running the USB example, connect the camera and verify that your account has access to the device. Ask the system administrator to review the supplied udev rule before installation. It grants broad device permissions. If the loader cannot find libusbcam.so, check the runtime library path for the selected architecture.

## Toolchain selection

Use a separate build directory per target. The ARCH value must match a toolchain filename without its OS suffix. Available definitions do not establish tested compatibility.

| Host | ARCH values |
| --- | --- |
| Linux | `x86_64-gnu`, `i386-gnu`, `aarch64-gnu`, `arm-gnueabi`, `arm-gnueabihf` |
| Windows | `x86-cl`, `x86_64-cl` |

For Linux ARM64 cross-compilation, select `aarch64-gnu` and provide aarch64-linux-gnu-gcc and aarch64-linux-gnu-g++.

## Network example

Review `sg_customization.ini` and `IP Config.png` against the actual board and host network. The network example initializes its server on port 6000. Check the server address and port before testing on an isolated device network. Keep the Camera Assistant configuration separate.

[Documentation home](../README.md)
