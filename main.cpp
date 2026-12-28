#include "pico/stdlib.h"
#include "drivers/st7789/st7789.hpp"
#include "libraries/pico_graphics/pico_graphics.hpp"

using namespace pimoroni;

// Pico Display 2.8" is 320x240
const int WIDTH = 320;
const int HEIGHT = 240;

// Initialize ST7789 on SPI0 with Pimoroni Display Pack pins
ST7789 st7789(WIDTH, HEIGHT, ROTATE_0, false, get_spi_pins(BG_SPI_FRONT));
PicoGraphics_PenRGB565 graphics(st7789.width, st7789.height, nullptr);

int main() {
    stdio_init_all();
    st7789.set_backlight(255);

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
    graphics.rectangle(Rect(10, 10, WIDTH - 20, HEIGHT - 20)); // Outer frame

    // Push framebuffer to display
    st7789.update(&graphics);

    while (true) {
        tight_loop_contents();
    }
}
