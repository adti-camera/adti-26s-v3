cmake_minimum_required(VERSION 3.11.0 FATAL_ERROR)

# detect cpu architecture and operating system
set(ARCH "x86_64-gnu" CACHE STRING "cpu architecture")
set(PROJECT_TOOLCHAIN_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../cmake/toolchain")
if(CMAKE_HOST_UNIX MATCHES "1")
	set(CMAKE_TOOLCHAIN_FILE ${PROJECT_TOOLCHAIN_DIR}/${ARCH}.linux.cmake)
elseif(CMAKE_HOST_WIN32 MATCHES "1")
	set(CMAKE_TOOLCHAIN_FILE ${PROJECT_TOOLCHAIN_DIR}/${ARCH}.win32.cmake)
else()
	message(FATAL_ERROR "unsupport OS - ${CMAKE_HOST_SYSTEM_NAME}")
endif()
if(NOT EXISTS ${CMAKE_TOOLCHAIN_FILE})
	message(FATAL_ERROR "${CMAKE_TOOLCHAIN_FILE} is not exists")
endif()

# project property
project(seagull-usbcam-terminal)

# check dependent packages
if(CMAKE_HOST_SYSTEM_NAME MATCHES "Linux")
	find_package(Threads REQUIRED)
	find_package(PkgConfig REQUIRED)

	set(CMAKE_CXX_FLAGS "-std=c++11 -Wall -fPIC -pthread ${CMAKE_CXX_FLAGS}")
	set(CMAKE_C_FLAGS "-std=c11 -Wall -fPIC -pthread ${CMAKE_C_FLAGS}")
	include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/dep-libusb-linux.cmake)

elseif(CMAKE_HOST_SYSTEM_NAME MATCHES "Windows")
	set(CMAKE_CXX_STANDARD 17)
	set(CMAKE_CXX_STANDARD_REQUIRED ON)

	include(${CMAKE_CURRENT_SOURCE_DIR}/../cmake/dep-libusb-win32.cmake)
endif()


# sample source files
set(SAMPLE_APP_SRCS
	${CMAKE_CURRENT_SOURCE_DIR}/src/sample_app.cpp)

set(SAMPLE_NETWORK_SRCS
	${CMAKE_CURRENT_SOURCE_DIR}/src/sample_network.cpp)


# execute files
add_executable(sample_app ${SAMPLE_APP_SRCS})
target_link_libraries(sample_app PRIVATE usbcam libusb-1.0)

add_executable(sample_network ${SAMPLE_NETWORK_SRCS})
target_link_libraries(sample_network PRIVATE usbcam libusb-1.0)
