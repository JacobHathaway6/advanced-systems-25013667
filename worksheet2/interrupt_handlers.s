global load_idt

; Loads the Interrupt Descriptor Table
; [esp + 4] contains the address of the IDT

load_idt:
    mov eax, [esp + 4]
    lidt [eax]
    ret
