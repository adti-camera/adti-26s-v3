# this is required
set(CMAKE_SYSTEM_NAME Linux)

# set cpu architecture
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# specify the cross compiler
set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)
set(LIBUSB_CROSS_COMPILE_ENVS CFLAGS=-fPIC)

# libusbcam
include_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/include)
link_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/x86_64)
