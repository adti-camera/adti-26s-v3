# this is required
set(CMAKE_SYSTEM_NAME Linux)

# set cpu architecture
set(CMAKE_SYSTEM_PROCESSOR i386)

# the args and envs of libusb
set(LIBUSB_CROSS_COMPILE_ARGS	--build=x86_64 --host=i386-linux)
set(LIBUSB_CROSS_COMPILE_ENVS	CFLAGS=-fPIC CFLAGS=-m32
								CXXFLAGS=-m32 LDFLAGS=-m32)

# compile options
add_compile_options(-m32)
set(CMAKE_C_COMPILER gcc)
set(CMAKE_C_FLAGS "-m32 ${CMAKE_C_FLAGS}")

set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_FLAGS "-m32 ${CMAKE_CXX_FLAGS}")

# libusbcam
include_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/include)
link_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/x86_32)
