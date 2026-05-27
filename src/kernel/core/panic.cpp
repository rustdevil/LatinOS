/**
 * @file panic.cpp
 * @brief Implementation of Halt and catch fire functions.
 */

#include "../include/kernel/core/panic.hpp"
#include "kernel/drivers/io.hpp"
#include <stdint.h>

void halt(void) {
    while (1) {
        __asm__ volatile("cli");
        __asm__ volatile("hlt");
    }
}

namespace panic_system::internal {
    void panic_print(const char *buf)
    {
        write_log(buf, LogLevel::STOP);
    }

    void kernel_panic_impl(const char *message, const char *file, int line)
    {
        // halt if panicked while panicking
        static uint8_t nesting = 0;
        if (nesting > 0) {
            halt();
        }
        nesting++;

        panic_print("\npanic: ");
        panic_print(message);
        panic_print("\n");

        panic_print("at file ");
        panic_print(file);
        panic_print(", line ");
        char line_str[12];
        itoa(line, line_str, 10);
        panic_print(line_str);

        __asm__ volatile("xchg %bx, %bx"); // Bochs breakpoint

        halt();
    }
}
