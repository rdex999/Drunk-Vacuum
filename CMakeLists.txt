cmake_minimum_required(VERSION 4.2)

set(CMAKE_CXX_STANDARD 26)
set(PICO_BOARD pico_w)
set(PICO_CXX_ENABLE_EXCEPTIONS 1)

include(pico-sdk/pico_sdk_init.cmake)

project(drunk_vacuum)

pico_sdk_init()

add_compile_options(-ffile-prefix-map=${CMAKE_SOURCE_DIR}/=)

add_subdirectory(lib)
add_subdirectory(src)
add_subdirectory(control/servo)

if(TARGET tinyusb_device)
    pico_enable_stdio_usb(lib 1)
    pico_enable_stdio_uart(lib 0)

    pico_enable_stdio_usb(drunk_vacuum 1)
    pico_enable_stdio_uart(drunk_vacuum 0)

    pico_enable_stdio_usb(servo_control 1)
    pico_enable_stdio_uart(servo_control 0)
elseif(PICO_ON_DEVICE)
    message("USB serial output will not be available because the TinyUSB submodule is not initialized in the SDK.")
endif()