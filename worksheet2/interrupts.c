#include "interrupts.h"
#include "drivers/pic.h"
#include "drivers/io.h"
#include "drivers/input_buffer.h"
#include "keyboard.h"
#include "terminal.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD 33

struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

static void interrupts_init_descriptor(s32int index, u32int address)
{
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
    idt_descriptors[index].offset_low = address & 0xFFFF;
    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0;
    idt_descriptors[index].type_and_attr = 0x8E;
}

void interrupts_install_idt(void)
{
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD,
                               (u32int)interrupt_handler_33);

    idt.address = (u32int)&idt_descriptors;
    idt.size = sizeof(idt_descriptors) - 1;
    load_idt((u32int)&idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    /* Enable IRQ1 (keyboard) on the master; mask all slave IRQs. */
    outb(PIC_1_DATA, 0xFD);
    outb(PIC_2_DATA, 0xFF);
}

void interrupt_handler(u32int interrupt)
{
    if (interrupt == INTERRUPTS_KEYBOARD)
    {
        while (inb(0x64) & 1)
        {
            u8int scan_code = keyboard_read_scan_code();
            u8int ascii;

            if (scan_code & 0x80)
                continue; /* Key release */

            ascii = keyboard_scan_code_to_ascii(scan_code);
            if (ascii == 0)
                continue;

            input_buffer_put((char)ascii);
            terminal_putchar((char)ascii);
        }

        pic_acknowledge(interrupt);
    }
}
