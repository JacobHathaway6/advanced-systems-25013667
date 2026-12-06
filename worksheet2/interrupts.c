#include "interrupts.h"
#include "drivers/pic.h"
#include "drivers/io.h"
#include "drivers/framebuffer.h"
#include "keyboard.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33
#define INPUT_BUFFER_SIZE 256

u8int input_buffer[INPUT_BUFFER_SIZE];
u8int buffer_index = 0;

struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

u32int BUFFER_COUNT;

void interrupts_init_descriptor(s32int index, u32int address)
{
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
    idt_descriptors[index].offset_low = address & 0xFFFF;

    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0x00;

    idt_descriptors[index].type_and_attr =
        (0x01 << 7) |
        (0x00 << 6) |
        (0x00 << 5) |
        0x0E;
}

void interrupts_install_idt()
{
    interrupts_init_descriptor(
        INTERRUPTS_KEYBOARD,
        (u32int) interrupt_handler_33
    );

    idt.address = (u32int) &idt_descriptors;
    idt.size = sizeof(struct IDTDescriptor)
             * INTERRUPTS_DESCRIPTOR_COUNT;

    load_idt((u32int) &idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    // Unmask keyboard interrupt (IRQ1)
    outb(0x21, inb(0x21) & ~(1 << 1));
}


static u32int terminal_cursor = 0;

void interrupt_handler(u32int interrupt)
{
    u8int input;
    u8int ascii;
    u32int i;

    switch (interrupt)
    {
        case INTERRUPTS_KEYBOARD:

            while (inb(0x64) & 1)
            {
                input = keyboard_read_scan_code();

                // Ignore key releases
                if (!(input & 0x80))
                {
                    if (input <= KEYBOARD_MAX_ASCII)
                    {
                        ascii = keyboard_scan_code_to_ascii(input);

                        if (ascii == '\b')
                        {
                            // Backspace
                            if (terminal_cursor > 0)
                            {
                                terminal_cursor--;

                                fb_write_cell(
                                    terminal_cursor,
                                    ' ',
                                    2,
                                    8
                                );

                                fb_move_cursor(terminal_cursor);
                            }
                        }
                        else if (ascii == '\n')
                        {
                            // Move to the start of the next line
                            terminal_cursor =
                                ((terminal_cursor / 80) + 1) * 80;

                            fb_move_cursor(terminal_cursor);
                        }
                        else if (ascii != 0)
                        {
                            // Display a regular character
                            fb_write_cell(
                                terminal_cursor,
                                ascii,
                                2,
                                8
                            );

                            terminal_cursor++;
                            fb_move_cursor(terminal_cursor);
                        }

                        // Clear screen if cursor reaches the bottom
                        if (terminal_cursor >= 80 * 25)
                        {
                            for (i = 0; i < 80 * 25; i++)
                            {
                                fb_write_cell(i, ' ', 2, 8);
                            }

                            terminal_cursor = 0;
                            fb_move_cursor(terminal_cursor);
                        }
                    }
                }
            }

            pic_acknowledge(interrupt);
            break;

        default:
            break;
    }
}

