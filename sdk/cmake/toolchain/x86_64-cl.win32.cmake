# this is required
set(CMAKE_SYSTEM_NAME Windows)

# set cpu architecture
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# libusbcam
include_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/include)
link_directories(AFTER SYSTEM ${CMAKE_CURRENT_SOURCE_DIR}/../third-party/libusbcam/x86_64-win32)
