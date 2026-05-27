#pragma once

#include <stdint.h>
#include <stddef.h>

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15
#define FB_NUM_COLS 80
#define FB_NUM_ROWS 25
#define FB_SCREEN_SIZE (FB_NUM_COLS * FB_NUM_ROWS)

enum class LogLevel {
    NONE,
    INFO,
    WARNING,
    ERROR,
    STOP
};

class Framebuffer
{
    private:
        size_t cursorPos;
        static volatile uint8_t * const fb;

        void write_cell(size_t index, char c, uint8_t fgColor, uint8_t bgColor);
        void move_cursor(uint16_t pos);
        void shift(int8_t n);
    public:
        Framebuffer();

        void clear();
        void write(const char *buf, uint8_t fgColor = 7, uint8_t bgColor = 0);
};

extern Framebuffer g_framebuffer;

#ifdef __cplusplus
extern "C" {
#endif
void outb(uint16_t port, uint8_t data);
#ifdef __cplusplus
}
#endif

void b_write(const char *buf);

char* itoa(int value, char* str, int base);

void write_log(const char *buf, LogLevel level);
