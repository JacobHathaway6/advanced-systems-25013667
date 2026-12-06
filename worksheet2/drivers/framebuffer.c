#include "framebuffer.h"
#include "io.h"

#define FB_ADDRESS       0x000B8000
#define FB_COMMAND_PORT  0x3D4
#define FB_DATA_PORT     0x3D5
#define FB_WIDTH         80
#define FB_HEIGHT        25

#define FB_GREEN         2
#define FB_DARK_GREY     8

char *fb = (char *) FB_ADDRESS;

void fb_write_cell(unsigned int i, char c,
                   unsigned char fg, unsigned char bg)
{
    fb[i * 2] = c;
    fb[i * 2 + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_move_cursor(unsigned short pos)
{
    outb(FB_COMMAND_PORT, 14);
    outb(FB_DATA_PORT, (pos >> 8) & 0xFF);

    outb(FB_COMMAND_PORT, 15);
    outb(FB_DATA_PORT, pos & 0xFF);
}

void fb_write(char *buf, unsigned int len)
{
    unsigned int i;

    for (i = 0; i < len; i++)
    {
        fb_write_cell(i, buf[i], FB_GREEN, FB_DARK_GREY);
    }

    fb_move_cursor(len);
}
