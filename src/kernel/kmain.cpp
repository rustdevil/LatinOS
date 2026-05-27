/**
 * @file kmain.cpp
 * @brief Main kernel entry point
 */

#include "kernel/drivers/io.hpp"

extern "C" {
    void kmain()
    {
        g_framebuffer.clear();
        g_framebuffer.write("LatinOS v0.1-dev\n");

        while (1);
    }
}
