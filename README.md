README

I apologise for the lack of screenshots, I have tried to paste in my results as much as possible.

## Worksheet 1

### Task 1

1:

My first program shows I can write and execute a basic x86 assembly function. My program defines two integer values in a global memory and it adds them together. The function 'asm_main' loads the first integer into my EAX register and uses the 'mov' function. It then uses the 'add' function to add the second integer to the EAX register. The result is printed using 'print_int' which is a function from 'asm_io.asm'. The C driver program is used to call the assembly function as this allows the assembly program to be executed through the standard 'main' function. The two integers used in my program are 10 and 20. The program
therefore outputs 30.

2:

My program shows how to actually receive integer input from the user in assembly language. The read_int function read a number and returns in in the EAX register. The program stores each number in memory using the mov instruction. The two values are loaded into EAX and added using the add instruction. The result is stored in a variable called result. My program then uses print_string to display text and print_int to display the numbers and final answer. The program was tested by entering 343 and 57, and it correctly displayed the sum of 400.

![Task 1](screenshots/task1.png)

## Task 2

1:

My program shows how to use loops and conditional jumps in x86 assembly. It reads the user's name one character at a time using the read_char function. Each character is stored in a memory buffer. A zero byte is added at the end to mark the end of the string. My program then asks the user how many times to print the welcome message. It uses the cmp instruction with conditional jumps to check that the number is greater than 50 and less than 100. Given that the number is valid, the loop prints a welcome message and the user's name on the end. The repetition counter becomes smaller each time using the dec instruction. The loop continues until the counter reaches zero. If the number is invalid, the program prints an error message.

![Task 2.1](screenshots/task2_1.png)
![Task 2.1 Invalid](screenshots/task2_1_invalid.png)

2:

My program defines an array containing the integers from 1 to 100. It calculates the total using a loop to visit each part of the array. The ESI register is used as a pointer to the current array element. The EAX register stores the running total while ECX is used as the loop counter. Each time the loop runs, the current element is added to EAX and ESI is increased by 4 bytes to point to the next integer. The loop instruction decreases ECX and repeats the loop until the counter reaches zero. Once all 100 elements have been processed, the program prints the total. The program was tested and produced the expected result of 5050.

![Task 2.2](screenshots/task2_2.png)

3:

My program extends the previous array summing program by letting the user to select a range of array positions. The user can enter a starting and ending position and the program checks that both values are between 1 and 100 and that the starting position is not greater than the ending position. The ESI register is used as a pointer to the first selected array element. The program calculates the right memory address by taking away one from the starting position and multiplying it by four as each integer occupies four bytes. The number of elements to sum is calculated by taking the starting position away from the ending position and adding one. A loop adds each selected array element to the running total and this moves the pointer forward by four bytes each time. My program was tested with valid and invalid ranges (As seen below).

	My output:

jacob2.hathaway@live.uwe.ac.uk@csctcloud:~/advanced-systems/worksheet1/src$ ./task2_3
Enter the starting position (1-100): 1
Enter the ending position (1-100): 100
The sum of that range is: 5050
jacob2.hathaway@live.uwe.ac.uk@csctcloud:~/advanced-systems/worksheet1/src$ ./task2_3
Enter the starting position (1-100): 10
Enter the ending position (1-100): 15
The sum of that range is: 75
jacob2.hathaway@live.uwe.ac.uk@csctcloud:~/advanced-systems/worksheet1/src$ ./task2_3
Enter the starting position (1-100): 5
Enter the ending position (1-100): 5
The sum of that range is: 5
jacob2.hathaway@live.uwe.ac.uk@csctcloud:~/advanced-systems/worksheet1/src$ ./task2_3
Enter the starting position (1-100): 0
Enter the ending position (1-100): 10
Error: invalid range. Use positions 1 to 100, with start <= end.
jacob2.hathaway@live.uwe.ac.uk@csctcloud:~/advanced-systems/worksheet1/src$ ./task2_3
Enter the starting position (1-100): 10
Enter the ending position (1-100): 101
Error: invalid range. Use positions 1 to 100, with start <= end.
jacob2.hathaway@live.uwe.ac.uk@csctcloud:~/advanced-systems/worksheet1/src$ ./task2_3
Enter the starting position (1-100): 20
Enter the ending position (1-100): 10
Error: invalid range. Use positions 1 to 100, with start <= end.


![Task 2.3](screenshots/task2_3.png)


## Task 3

I created a Makefile to compile and link the assembly programs for Tasks 1 and 2 more automatically. The Makefile contains an 'all' target, which builds all five programs when I run 'make' from the repository root. I added a 'clean' target to remove the generated object files and executables. This allows the programs to be rebuilt from the original source files. The Makefile uses variables for the compiler, assembler and source directory. This makes the build commands easier to maintain.


![Task 3](screenshots/task3.png)


### Worksheet 2 Part 1

## Task 1

I copied down the minimal assembly kernel using NASM from the worksheet. The kernel includes the Multiboot magic number, flags and checksum so GRUB can recognise it as an operating system. When GRUB transfers control to the 'loader' entry point, the kernel sets the EAX register to '0xCAFEBABE' and enters an infinite loop.

The script sets 'loader' as the entry point and aligns the text, read-only data, data and BSS sections to 4 KB boundaries.

I created a new Makefile to automate assembling, linking and creating the bootable ISO. The 'all' target builds 'os.iso'. 'run' starts the ISO in QEMU and records CPU execution information in 'logQ.txt'. The 'clean' target removes generated files.

When I ran the ISO in QEMU, GRUB displayed the OS boot menu and loaded the kernel. The kernel then entered an infinite loop and the screen remained blank. This is expected because the kernel does not currently have display functionality. I exited QEMU using its terminal escape sequence, Ctrl+A followed by X.

I booted the ISO using QEMU for a test. The CPU log repeatedly showed EAX=cafebabe which confirms that the kernel successfully set the EAX register to the required value. The repeated output was caused by the kernel's infinite loop.


## Task 2

I improved the assembly loader to set up a 4096-byte stack and call the C function 'sum_of_three'. The function returns 6 in EAX. The loader then calls 'kmain' and this tests 'multiply_two' and 'subtract_two' and returns 25. The assembly adds both results, giving a final result of 31. I updated the Makefile to compile the C source and link it with the assembly loader to create the kernel ELF file and bootable ISO.

I added the framebuffer driver by creating a low-level I/O function called 'outb'. This function is written in assembly and allows C code to send data to hardware I/O ports. I created 'io.h' to declare the function so it can be used by the framebuffer driver.

### Worksheet 2 Part 2

I carried on the I/O library with an inb function to read a byte from a hardware I/O port. The port number is passed as a function argument, placed into the DX register and the in instruction reads the value into AL. The function returns the byte to the C code. I created drivers/types.h to define the integer types for the operating system. These include unsigned and signed 8-bit, 16-bit and 32-bit types. I also defined the framebuffer colour constants BLACK, BLUE and LIGHT_GREY so they can be used throughout the code easily. I created drivers/pic.h to define the I/O port addresses and configuration constants for the PIC. The header also declares pic_remap() and pic_acknowledge() and will be used to configure the PIC and acknowledge handled interrupts. I created pic.c to improve the PIC setup and interrupt acknowledgement functions that were declared in pic.h. The pic_remap() function reconfigures the master and slave PICs to use the correct interrupt offsets. The pic_acknowledge() function sends an acknowledgement to the PIC after an interrupt has been handled. I created interrupts.h to define the structures needed for the Interrupt Descriptor Table. The IDTDescriptor structure stores the address and attributes of an interrupt handler. The cpu_state and stack_state structures show the processor state that is saved when an interrupt error occurs. I created interrupt_handlers.s for the assembly function load_idt. The function retrieves the IDT address from the stack and uses the lidt instruction to load it into the processor. This lets the processor use the interrupt descriptor table when handling interrupts. I created interrupt_asm.s to define the generic interrupt handling routine. The handler saves the processor registers before calling the C interrupt handler. It then restores the registers afterwards. I used the macro no_error_code_interrupt_handler to create interrupt handler 33 for keyboard input. I created hardware_interrupt_enabler.h to declare functions for enabling and disabling hardware interrupts. In hardware_interrupt_enabler.s, I added these functions using the sti and cli assembly instructions. This lets the operating system control when hardware interrupts are enabled or disabled. I created interrupts.c to set up the Interrupt Descriptor Table (IDT). The IDT stores the addresses of interrupt handlers so the CPU knows which code to run. I registered interrupt 33 for the keyboard and remapped the PIC to avoid conflicts. I also unmasked IRQ1 so keyboard interrupts can reach the CPU. I created keyboard.h to declare the keyboard input functions. It defines the maximum scan code value and uses u8int for scan code data. The functions read a keyboard scan code and convert it into an ASCII character. I created keyboard.c to read keyboard scan codes from port 0x60. The scan code is converted into an ASCII character using a switch statement. Key release codes and unsupported keys return 0. The mapping includes letters, numbers, punctuation, Enter, Backspace and numpad keys. I had to update the keyboard interrupt handler to display keyboard input. I used fb_write_cell to write characters at the current cursor position. Backspace removes the previous character and Enter moves to the next line. When the cursor reaches the bottom of the screen, the display is cleared. I updated the Makefile to compile and link the keyboard and interrupt components. The C files are compiled as 32-bit freestanding code. The assembly files are assembled into ELF object files using NASM. The new objects are linked into kernel.elf so the interrupt code is included in the OS. I cleaned the previous build and rebuilt the make operating system. This checks that the keyboard, PIC and interrupt source files compile and link. The build also makes a ISO image that can be booted in QEMU. I fixed my assembly interrupt handler so that it passes the interrupt number to the C handler.
The interrupt number is taken from the stack after the CPU registers are saved. This makes sure the C function receives the right value instead of reading an invalid stack data.
