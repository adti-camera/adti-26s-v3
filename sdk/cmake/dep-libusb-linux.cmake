include(ExternalProject)


# setup the path of libusb archive
set(LIBUSB_ARCHIVE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusb)
set(LIBUSB_ARCHIVE_FILE ${LIBUSB_ARCHIVE_PATH}/libusb-1.0.23.tar.bz2)
set(LIBUSB_OUTPUT_PATH  ${CMAKE_BINARY_DIR}/libusb-prefix)


# generate configure args
set(LIBUSB_CONFIGURE_ARGS	--enable-shared=no
							--enable-udev=no
							--prefix=${LIBUSB_OUTPUT_PATH}
							${LIBUSB_CROSS_COMPILE_ARGS}
							${LIBUSB_CROSS_COMPILE_ENVS})


# add libusb project
ExternalProject_Add(
	libusb
	URL               ${LIBUSB_ARCHIVE_FILE}
	BINARY_DIR        libusb-prefix/src/libusb
	CONFIGURE_COMMAND ./configure ${LIBUSB_CONFIGURE_ARGS}
	BUILD_COMMAND     make
	INSTALL_COMMAND   make install
)


# import libusb-1.0.a
set(LIBUSB_FILE    ${LIBUSB_OUTPUT_PATH}/lib/libusb-1.0.a)
set(LIBUSB_INCLUDE ${LIBUSB_OUTPUT_PATH}/include)

add_library(libusb-1.0 STATIC IMPORTED)
set_property(TARGET libusb-1.0 PROPERTY IMPORTED_LOCATION ${LIBUSB_FILE})

if(NOT EXISTS ${LIBUSB_INCLUDE})
	file(MAKE_DIRECTORY ${LIBUSB_INCLUDE})
endif()
target_include_directories(libusb-1.0 INTERFACE ${LIBUSB_INCLUDE})

add_dependencies(libusb-1.0 libusb)
