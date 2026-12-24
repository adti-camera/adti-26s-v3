# this is required
set(CMAKE_SYSTEM_NAME Linux)

# set cpu architecture
set(CMAKE_SYSTEM_PROCESSOR arm)

# specify the cross compiler
set(CMAKE_C_COMPILER arm-linux-gnueabihf-gcc)
set(CMAKE_CXX_COMPILER arm-linux-gnueabihf-g++)
set(LIBUSB_CROSS_COMPILE_ARGS	--build=x86_64 --host=arm-linux-gnueabihf)
set(LIBUSB_CROSS_COMPILE_ENVS	CFLAGS=-fPIC CC=arm-linux-gnueabihf-gcc
								CXX=arm-linux-gnueabihf-g++)

# libusbcam
include_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/include)
link_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/armhf_32)
