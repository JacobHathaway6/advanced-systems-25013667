#include "../drivers/framebuffer.h"
#include "../interrupts.h"
#include "../hardware_interrupt_enabler.h"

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
    char message[] = "Operating System Test";
    fb_write(message, sizeof(message) - 1);
    
    interrupts_install_idt();

    enable_hardware_interrupts();

    while (1)
    {
         __asm__ volatile("hlt");
    }
    int product = multiply_two(4, 5);
    int difference = subtract_two(9, 4);

    return product + difference;
}
