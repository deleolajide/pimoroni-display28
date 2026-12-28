cmake_minimum_required(VERSION 3.13)

# Target the Raspberry Pi Pico 2 W (RP2350)
set(PICO_BOARD pico2_w)
set(PICO_PLATFORM rp2350)

include(pico_sdk_import.cmake)
include($ENV{PIMORONI_PICO_PATH}/pimoroni_pico_import.cmake)

project(pico2w_display28_test C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(${PROJECT_NAME} main.cpp)

# Include Pimoroni ST7789 and PicoGraphics drivers
include(common/pimoroni_bus)
include(drivers/st7789/st7789)
include(libraries/pico_graphics/pico_graphics)

target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    hardware_spi
    hardware_pwm
    hardware_dma
    pimoroni_bus
    st7789
    pico_graphics
)

# Generate .uf2 firmware file
pico_add_extra_outputs(${PROJECT_NAME})
