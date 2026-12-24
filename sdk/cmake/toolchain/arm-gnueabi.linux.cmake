# this is required
set(CMAKE_SYSTEM_NAME Linux)

# set cpu architecture
set(CMAKE_SYSTEM_PROCESSOR arm)

# specify the cross compiler
set(CMAKE_C_COMPILER arm-linux-gnueabi-gcc)
set(CMAKE_CXX_COMPILER arm-linux-gnueabi-g++)
set(LIBUSB_CROSS_COMPILE_ARGS	--build=x86_64 --host=arm-linux-gnueabi)
set(LIBUSB_CROSS_COMPILE_ENVS	CFLAGS=-fPIC CC=arm-linux-gnueabi-gcc
								CXX=arm-linux-gnueabi-g++)

# libusbcam
include_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/include)
link_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/armel_32)
