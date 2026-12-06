#include "../drivers/input_buffer.h"
#include "../interrupts.h"
#include "../hardware_interrupt_enabler.h"
#include "../terminal.h"

int sum_of_three(int arg1, int arg2, int arg3)
{
    return arg1 + arg2 + arg3;
}

int multiply_two(int a, int b)
{
    return a * b;
}

int subtract_two(int a, int b)
{
    return a - b;
}

int kmain(void)
{
    input_buffer_init();
    terminal_init();
    terminal_write("Operating System Test\n");

    interrupts_install_idt();
    enable_hardware_interrupts();

    terminal_run();

    return 0;
}
