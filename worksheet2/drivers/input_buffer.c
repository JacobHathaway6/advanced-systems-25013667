#include "input_buffer.h"

static char input_buffer[INPUT_BUFFER_SIZE];
static u32int head;
static u32int tail;
static u32int count;

void input_buffer_init(void)
{
    head = 0;
    tail = 0;
    count = 0;
}

void input_buffer_put(char c)
{
    /* Called by the keyboard interrupt handler (single producer). */
    if (count >= INPUT_BUFFER_SIZE)
        return;

    input_buffer[head] = c;
    head = (head + 1) % INPUT_BUFFER_SIZE;
    count++;
}

int getc(void)
{
    int result;
    unsigned long flags;

    /* Keep the consumer's read/update atomic with respect to IRQ1. */
    __asm__ volatile("pushfl; popl %0; cli" : "=r" (flags) : : "memory");

    if (count == 0)
        result = -1;
    else
    {
        result = (unsigned char)input_buffer[tail];
        tail = (tail + 1) % INPUT_BUFFER_SIZE;
        count--;
    }

    if (flags & 0x200)
        __asm__ volatile("sti" : : : "memory");

    return result;
}

int readline(char *buffer, u32int size)
{
    u32int index = 0;
    int c;

    if (buffer == 0 || size == 0)
        return -1;

    /* Consume through Enter even if the caller's buffer fills. */
    for (;;)
    {
        while ((c = getc()) == -1)
            __asm__ volatile("pause");

        if (c == '\n')
            break;

        if (c == '\b' || c == 0x7F)
        {
            if (index > 0)
                index--;
            continue;
        }

        if (index < size - 1)
            buffer[index++] = (char)c;
    }

    buffer[index] = '\0';
    return (int)index;
}
