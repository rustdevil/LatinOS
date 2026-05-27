/**
 * @file io.cpp
 * @brief Implementation of framebuffer and I/O functions.
 */

#include "../include/kernel/drivers/io.hpp"
#include "kernel/drivers/io.hpp"
#include <stdint.h>

volatile uint8_t * const Framebuffer::fb = (volatile uint8_t*)0x000B8000;

Framebuffer g_framebuffer;

Framebuffer::Framebuffer() : cursorPos(0) {}

void Framebuffer::write_cell(size_t index, char c, uint8_t fgColor, uint8_t bgColor)
{
    fb[index * 2] = (uint8_t)c;
    fb[(index * 2) + 1] = (uint8_t)(((bgColor & 0x0F) << 4) | (fgColor & 0x0F));
}

void Framebuffer::move_cursor(uint16_t pos)
{
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, ((pos >> 8) & 0x00FF));
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0x00FF);
}

void Framebuffer::shift(int8_t n) {
    uint8_t c = 0;

    if (n < 0)
    {
        uint8_t coefficient = (n < 0) ? -n : n;
        for (size_t i = 0; i < FB_SCREEN_SIZE; i++) {
            if (i < (FB_NUM_COLS * coefficient)) {
                fb[i * 2] = ' ';
                continue;
            }

            c = fb[i * 2];
            fb[i * 2] = ' ';

            write_cell(i - (FB_NUM_COLS * coefficient), c, 7, 0);
        }
    }
}

void Framebuffer::clear()
{
    for (size_t i = 0; i < FB_SCREEN_SIZE; i++)
    {
        write_cell(i, ' ', 0, 0);
    }
}

void Framebuffer::write(const char *buf, uint8_t fgColor, uint8_t bgColor)
{
    while (*buf != '\0')
    {
        if (cursorPos >= FB_SCREEN_SIZE)
        {
            shift(-1);
            cursorPos = FB_SCREEN_SIZE - FB_NUM_COLS;
        }

        if (*buf == '\n')
        {
            if (cursorPos % FB_NUM_COLS == 0)
            {
                cursorPos += FB_NUM_COLS;
            } else {
                cursorPos = ((cursorPos + FB_NUM_COLS - 1) / FB_NUM_COLS) * FB_NUM_COLS;
            }
        } else {
            write_cell(cursorPos, *buf, fgColor, bgColor);
            cursorPos++;
        }

        move_cursor(cursorPos);
        buf++;
    }
}

void b_write(const char *buf)
{
    while (*buf != '\0') {
        // Write to Bochs port (e9 hack)
        outb(0xe9, *buf);
        buf++;
    }
}

char* itoa(int value, char* str, int base)
{
    char *rc;
    char *ptr;
    char *low;

    // Check for supported base
    if (base < 2 || base > 36) {
        *str = '\0';
        return str;
    }

    rc = ptr = str;

    // Set sign
    if (value < 0 && base == 10) {
        *ptr++ = '-';
    }

    low = ptr;

    // Extract digits
    int t_val = value;
    do {
        int res = t_val % base;
        if (res < 0) res = -res; // Handle negative remainders safely
        *ptr++ = "0123456789abcdefghijklmnopqrstuvwxyz"[res];
        t_val /= base;
    } while (t_val != 0);

    // Terminate string
    *ptr-- = '\0';

    // Invert the digits
    while (low < ptr) {
        char tmp = *low;
        *low++ = *ptr;
        *ptr-- = tmp;
    }

    return rc;
}

void write_log(const char *buf, LogLevel level)
{
    const uint8_t fgColor = [level]() {
        switch (level) {
            case LogLevel::WARNING: return 14;
            case LogLevel::ERROR:   return 12;
            case LogLevel::STOP:    return 15;
            default: return 7;
        }
    }();

    g_framebuffer.write(buf, fgColor);
    b_write(buf);
}
