# this is required
set(CMAKE_SYSTEM_NAME Linux)

# set cpu architecture
set(CMAKE_SYSTEM_PROCESSOR aarch64)

# specify the cross compiler
set(CMAKE_C_COMPILER aarch64-linux-gnu-gcc)
set(CMAKE_CXX_COMPILER aarch64-linux-gnu-g++)
set(LIBUSB_CROSS_COMPILE_ARGS	--build=x86_64 --host=aarch64-linux)
set(LIBUSB_CROSS_COMPILE_ENVS	CFLAGS=-fPIC CC=aarch64-linux-gnu-gcc
								CXX=aarch64-linux-gnu-g++)

# libusbcam
include_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/include)
link_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/arm_64)
