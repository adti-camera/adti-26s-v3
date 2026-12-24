# extract archive
include(FetchContent)
FetchContent_Declare(
	libusb
	URL ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusb/libusb-1.0.23.tar.bz2
)
FetchContent_GetProperties(libusb)
if(NOT libusb_POPULATED)
	FetchContent_Populate(libusb)
endif()

# build libusb-1.0.a
set(LIBUSB_ROOT ${CMAKE_CURRENT_BINARY_DIR}/_deps/libusb-src)

set(LIBUSB_SRCS ${LIBUSB_ROOT}/libusb/core.c
                ${LIBUSB_ROOT}/libusb/io.c
                ${LIBUSB_ROOT}/libusb/sync.c
                ${LIBUSB_ROOT}/libusb/hotplug.c
                ${LIBUSB_ROOT}/libusb/strerror.c
                ${LIBUSB_ROOT}/libusb/descriptor.c
                ${LIBUSB_ROOT}/libusb/os/poll_windows.c
                ${LIBUSB_ROOT}/libusb/os/threads_windows.c
                ${LIBUSB_ROOT}/libusb/os/windows_usbdk.c
                ${LIBUSB_ROOT}/libusb/os/windows_winusb.c
                ${LIBUSB_ROOT}/libusb/os/windows_nt_common.c
)

add_library(libusb-1.0 STATIC ${LIBUSB_SRCS})
target_include_directories(libusb-1.0
	PRIVATE
	${LIBUSB_ROOT}/msvc ${LIBUSB_ROOT}/libusb)

target_compile_definitions(libusb-1.0 PRIVATE _LIB _CRT_SECURE_NO_WARNINGS)
target_compile_definitions(libusb-1.0 PRIVATE WINVER=0x0501 _WIN32_WINNT=0x0501)
