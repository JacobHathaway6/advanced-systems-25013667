#include "input_buffer.h"

static char input_buffer[INPUT_BUFFER_SIZE];

static u32int head = 0;
static u32int tail = 0;
static u32int count = 0;
static u32int current_line_chars = 0;

void input_buffer_init(void)
{
    head = 0;
    tail = 0;
    count = 0;
    current_line_chars = 0;
}

void input_buffer_put(char c)
{
    if (count >= INPUT_BUFFER_SIZE)
        return;

    input_buffer[head] = c;
    head = (head + 1) % INPUT_BUFFER_SIZE;
    count++;

    if (c == '\n')
        current_line_chars = 0;
    else
        current_line_chars++;
}

void input_buffer_backspace(void)
{
    if (current_line_chars == 0 || count == 0)
        return;

    head = (head == 0) ? INPUT_BUFFER_SIZE - 1 : head - 1;
    count--;
    current_line_chars--;
}

int getc(void)
{
    if (count == 0)
        return -1;

    char c = input_buffer[tail];
    tail = (tail + 1) % INPUT_BUFFER_SIZE;
    count--;

    return (int)c;
}

int readline(char *buffer, u32int size)
{
    if (buffer == 0 || size == 0)
        return -1;

    u32int index = 0;

    while (index < size - 1)
    {
        int c = getc();

        if (c == -1 || c == '\n')
            break;

        buffer[index++] = (char)c;
    }

    buffer[index] = '\0';
    return (int)index;
}
