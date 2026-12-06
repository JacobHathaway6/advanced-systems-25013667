; Generic Interrupt Handler

extern interrupt_handler

%macro no_error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword 0
    push dword %1
    jmp common_interrupt_handler
%endmacro

%macro error_code_interrupt_handler 1
global interrupt_handler_%1
interrupt_handler_%1:
    push dword %1
    jmp common_interrupt_handler
%endmacro

common_interrupt_handler:
    ; Save the registers
    push eax
    push ebx
    push ecx
    push edx
    push ebp
    push esi
    push edi

    ; Pass the interrupt number to the C function
    ; After saving 7 registers, interrupt number is at [esp + 28]
    mov eax, [esp + 28]
    push eax
    call interrupt_handler
    add esp, 4

    ; Restore the registers
    pop edi
    pop esi
    pop ebp
    pop edx
    pop ecx
    pop ebx
    pop eax

    ; Restore the stack
    add esp, 8

    ; Return from the interrupt
    iret

no_error_code_interrupt_handler 33
