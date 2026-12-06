#include "terminal.h"
#include "drivers/framebuffer.h"
#include "drivers/input_buffer.h"

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 25
#define SCREEN_CELLS (SCREEN_WIDTH * SCREEN_HEIGHT)

static unsigned int cursor_position;

static void terminal_scroll(void)
{
    unsigned int cell;

    for (cell = 0; cell < (SCREEN_HEIGHT - 1) * SCREEN_WIDTH; cell++)
    {
        /* Read the VGA text cell and copy character/attribute to prior row. */
        volatile unsigned char *video = (volatile unsigned char *)0xB8000;
        video[cell * 2] = video[(cell + SCREEN_WIDTH) * 2];
        video[cell * 2 + 1] = video[(cell + SCREEN_WIDTH) * 2 + 1];
    }

    for (cell = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH;
         cell < SCREEN_CELLS; cell++)
        fb_write_cell(cell, ' ', 2, 8);

    cursor_position = (SCREEN_HEIGHT - 1) * SCREEN_WIDTH;
}

void terminal_init(void)
{
    unsigned int cell;

    cursor_position = 0;
    for (cell = 0; cell < SCREEN_CELLS; cell++)
        fb_write_cell(cell, ' ', 2, 8);
    fb_move_cursor(0);
}

void terminal_putchar(char c)
{
    if (c == '\n')
    {
        cursor_position = ((cursor_position / SCREEN_WIDTH) + 1) * SCREEN_WIDTH;
    }
    else if (c == '\b' || c == 0x7F)
    {
        if (cursor_position > 0)
        {
            cursor_position--;
            fb_write_cell(cursor_position, ' ', 2, 8);
        }
    }
    else if (c >= ' ')
    {
        if (cursor_position >= SCREEN_CELLS)
            terminal_scroll();

        fb_write_cell(cursor_position, c, 2, 8);
        cursor_position++;
    }

    while (cursor_position >= SCREEN_CELLS)
        terminal_scroll();

    fb_move_cursor((unsigned short)cursor_position);
}

void terminal_write(const char *text)
{
    while (*text)
        terminal_putchar(*text++);
}

static int strings_equal(const char *a, const char *b)
{
    while (*a && *b && *a == *b)
    {
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static void command_help(void)
{
    terminal_write("Commands: help, echo [text], clear, version, shutdown\n");
}

static void execute_command(char *line)
{
    char *command;
    char *args;
    char *p;

    while (*line == ' ' || *line == '\t')
        line++;

    if (*line == '\0')
        return;

    command = line;
    p = line;
    while (*p && *p != ' ' && *p != '\t')
        p++;

    if (*p)
    {
        *p++ = '\0';
        while (*p == ' ' || *p == '\t')
            p++;
    }
    args = p;

    if (strings_equal(command, "help"))
        command_help();
    else if (strings_equal(command, "echo"))
    {
        terminal_write(args);
        terminal_putchar('\n');
    }
    else if (strings_equal(command, "clear"))
        terminal_init();
    else if (strings_equal(command, "version"))
        terminal_write("Worksheet 2 OS - Inputs & Interrupts\n");
    else if (strings_equal(command, "shutdown"))
        terminal_write("Shutdown requested. You can close the QEMU window.\n");
    else
    {
        terminal_write("Unknown command: ");
        terminal_write(command);
        terminal_putchar('\n');
        terminal_write("Type 'help' for available commands.\n");
    }
}

void terminal_run(void)
{
    char line[INPUT_BUFFER_SIZE];

    for (;;)
    {
        terminal_write("myos> ");
        readline(line, sizeof(line));
        execute_command(line);
    }
}
