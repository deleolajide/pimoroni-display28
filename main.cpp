#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include "drivers/st7789/st7789.hpp"
#include "libraries/pico_graphics/pico_graphics.hpp"

using namespace pimoroni;

const int WIDTH = 320;
const int HEIGHT = 240;

int main() {
    stdio_init_all();

    // Turn off the bright onboard RGB LED (GP26, GP27, GP28 are active-low)
    for (uint pin : {26, 27, 28}) {
        gpio_init(pin);
        gpio_set_dir(pin, GPIO_OUT);
        gpio_put(pin, 1);
    }

    // Explicit SPI pins for Pimoroni Pico Display Pack 2.8"
    // {spi_inst, cs, sck, mosi, miso, dc, bl}
    SPIPins display_pins = {
        spi0,
        17,         // CS
        18,         // SCK
        19,         // MOSI
        PIN_UNUSED, // MISO
        16,         // DC
        PIN_UNUSED  // Manage BL manually on GP20 below
    };

    // Allocate the 320x240 RGB565 framebuffer
    uint16_t* framebuffer = new uint16_t[WIDTH * HEIGHT];

    ST7789 st7789(WIDTH, HEIGHT, ROTATE_0, false, display_pins);
    PicoGraphics_PenRGB565 graphics(st7789.width, st7789.height, framebuffer);

    // Enable the AP2502 backlight driver on GP20 directly
    gpio_init(20);
    gpio_set_dir(20, GPIO_OUT);
    gpio_put(20, 1);

    // Define colours
    Pen BG     = graphics.create_pen(20, 24, 36);
    Pen CYAN   = graphics.create_pen(0, 220, 255);
    Pen YELLOW = graphics.create_pen(255, 210, 0);
    Pen PINK   = graphics.create_pen(255, 60, 140);

    // Clear background
    graphics.set_pen(BG);
    graphics.clear();

    // Draw vector triangle (polygon)
    graphics.set_pen(CYAN);
    std::vector<Point> triangle = {
        Point(160, 35),
        Point(235, 165),
        Point(85, 165)
    };
    graphics.polygon(triangle);

    // Draw vector circle & border lines
    graphics.set_pen(YELLOW);
    graphics.circle(Point(160, 120), 30);

    graphics.set_pen(PINK);
    graphics.line(Point(20, 200), Point(300, 200));
    graphics.rectangle(Rect(10, 10, WIDTH - 20, HEIGHT - 20));

    // Push framebuffer to display
    st7789.update(&graphics);

    while (true) {
        tight_loop_contents();
    }
}
