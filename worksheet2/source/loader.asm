global loader
extern sum_of_three
extern kmain

MAGIC_NUMBER equ 0x1BADB002
FLAGS        equ 0x0
CHECKSUM     equ -MAGIC_NUMBER
KERNEL_STACK_SIZE equ 4096

section .bss
align 4
kernel_stack:
    resb KERNEL_STACK_SIZE

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE

    ; Call sum_of_three(1, 2, 3)
    push dword 3
    push dword 2
    push dword 1
    call sum_of_three
    add esp, 12

    ; Save the result of sum_of_three
    mov ebx, eax

    ; Call the other C function tests
    call kmain

    ; Add both results together
    add eax, ebx

.loop:
    jmp .loop
