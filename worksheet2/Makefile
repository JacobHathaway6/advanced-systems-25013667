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

kernel.elf: source/loader.o source/kernel.o drivers/io.o drivers/framebuffer.o source/link.ld
	$(LD) -T source/link.ld -melf_i386 source/loader.o source/kernel.o drivers/io.o drivers/framebuffer.o -o kernel.elf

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
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f source/*.o drivers/*.o kernel.elf os.iso iso/boot/kernel.elf logQ.txt

.PHONY: all run clean
