cmake_minimum_required(VERSION 4.2)

set(CMAKE_CXX_STANDARD 26)
set(PICO_BOARD pico_w)
#set(PICO_SDK_PATH "./pico-sdk")

include(pico-sdk/pico_sdk_init.cmake)

project(drunk_vacuum)

pico_sdk_init()

link_libraries(pico_stdlib)

add_subdirectory(src)
add_subdirectory(control/servo)

if(TARGET tinyusb_device)
    pico_enable_stdio_usb(drunk_vacuum 1)
    pico_enable_stdio_uart(drunk_vacuum 0)
elseif(PICO_ON_DEVICE)
    message("USB serial output will not be available because the TinyUSB submodule is not initialized in the SDK.")
endif()