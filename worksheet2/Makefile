NASM = nasm
LD = ld
CC = gcc

all: os.iso

source/loader.o: source/loader.asm
	$(NASM) -f elf $< -o $@

source/kernel.o: source/kernel.c
	$(CC) -m32 -ffreestanding -fno-stack-protector -fno-pie -c $< -o $@

drivers/io.o: drivers/io.asm
	$(NASM) -f elf $< -o $@

drivers/framebuffer.o: drivers/framebuffer.c drivers/framebuffer.h drivers/io.h
	$(CC) -m32 -ffreestanding -fno-stack-protector -fno-pie -c $< -o $@

drivers/input_buffer.o: drivers/input_buffer.c drivers/input_buffer.h drivers/types.h
	$(CC) -m32 -ffreestanding -fno-stack-protector -fno-pie -c $< -o $@

terminal.o: terminal.c terminal.h drivers/framebuffer.h drivers/input_buffer.h
	$(CC) -m32 -ffreestanding -fno-stack-protector -fno-pie -c $< -o $@

drivers/pic.o: drivers/pic.c drivers/pic.h drivers/io.h drivers/types.h
	$(CC) -m32 -ffreestanding -fno-stack-protector -fno-pie -c $< -o $@

keyboard.o: keyboard.c keyboard.h drivers/io.h drivers/types.h
	$(CC) -m32 -ffreestanding -fno-stack-protector -fno-pie -c $< -o $@

interrupts.o: interrupts.c interrupts.h keyboard.h drivers/pic.h drivers/io.h drivers/input_buffer.h terminal.h
	$(CC) -m32 -ffreestanding -fno-stack-protector -fno-pie -c $< -o $@

interrupt_asm.o: interrupt_asm.s
	$(NASM) -f elf $< -o $@

interrupt_handlers.o: interrupt_handlers.s
	$(NASM) -f elf $< -o $@

hardware_interrupt_enabler.o: hardware_interrupt_enabler.s
	$(NASM) -f elf $< -o $@

kernel.elf: source/loader.o source/kernel.o drivers/io.o drivers/framebuffer.o drivers/input_buffer.o drivers/pic.o keyboard.o interrupts.o terminal.o interrupt_asm.o interrupt_handlers.o hardware_interrupt_enabler.o source/link.ld
	$(LD) -T source/link.ld -melf_i386 source/loader.o source/kernel.o drivers/io.o drivers/framebuffer.o drivers/input_buffer.o drivers/pic.o keyboard.o interrupts.o terminal.o interrupt_asm.o interrupt_handlers.o hardware_interrupt_enabler.o -o kernel.elf

iso/boot/kernel.elf: kernel.elf
	cp kernel.elf iso/boot/kernel.elf

os.iso: iso/boot/kernel.elf
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o os.iso \
		iso

run: os.iso
	qemu-system-i386 -display curses -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

run-curses: run

clean:
	rm -f source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run run-curses clean
