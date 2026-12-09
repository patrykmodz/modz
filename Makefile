CC = gcc
LD = ld
QEMU = qemu-system-x86_64

LIMINE_DIR = dependencies/limine
LIMINE_BIN = $(LIMINE_DIR)/bin

CFLAGS = -std=gnu11 \
         -O2 \
         -Wall -Wextra \
         -ffreestanding \
         -fno-stack-protector \
         -fno-pic \
         -fno-pie \
         -mno-red-zone \
         -mcmodel=kernel \
         -mgeneral-regs-only \
         -Idependencies/limine-protocol/include \
         -Ilib \
         -Idrivers/framebuffer

LDFLAGS = -nostdlib \
          -static \
          -z max-page-size=0x1000 \
          -T kernel/linker.ld

OBJECTS = build/kernel.o \
          build/framebuffer.o \
          build/font.o \
          build/console.o \
          build/lib.o \
          build/gdt.o \
          build/gdt_load.o \
          build/idt.o \
          build/idt_load.o \
          build/interrupts.o \
          build/pic.o \
          build/panic.o \

.PHONY: all clean limine iso run

all: build/modz.elf

build:
	mkdir -p build

build/kernel.o: kernel/kernel.c \
                dependencies/limine-protocol/include/limine.h \
                drivers/framebuffer/framebuffer.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/framebuffer.o: drivers/framebuffer/framebuffer.c \
                     drivers/framebuffer/framebuffer.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/font.o: drivers/display/font.c \
              drivers/display/font.h \
              drivers/display/font_data.h \
              drivers/framebuffer/framebuffer.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/console.o: drivers/display/console.c \
                 drivers/display/console.h \
                 drivers/display/font.h \
                 drivers/display/font_data.h \
                 drivers/framebuffer/framebuffer.h | build
	$(CC) $(CFLAGS) -c $< -o $@

# GDT
build/gdt.o: arch/x86_64/gdt.c arch/x86_64/gdt.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/gdt_load.o: arch/x86_64/gdt_load.S | build
	$(CC) $(CFLAGS) -c $< -o $@

# IDT
build/idt.o: arch/x86_64/idt.c arch/x86_64/idt.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/idt_load.o: arch/x86_64/idt_load.S | build
	$(CC) $(CFLAGS) -c $< -o $@

build/interrupts.o: arch/x86_64/interrupts.S | build
	$(CC) $(CFLAGS) -c $< -o $@

# PIC
build/pic.o: drivers/interrupt/pic.c drivers/interrupt/pic.h lib/lib_interface.h | build
	$(CC) $(CFLAGS) -c $< -o $@

# kernel panic
build/panic.o: kernel/panic.c kernel/panic.h \
               drivers/display/console.h lib/lib_interface.h | build
	$(CC) $(CFLAGS) -c $< -o $@

# lib
build/lib.o: build/uint64_string.o build/uint64_hex_string.o build/memory.o build/io.o
	$(LD) -r -o $@ $^

build/uint64_string.o: lib/uint64_string.c lib/lib_interface.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/uint64_hex_string.o: lib/uint64_hex_string.c lib/lib_interface.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/memory.o: lib/memory.c lib/lib_interface.h | build
	$(CC) $(CFLAGS) -c $< -o $@

build/io.o: lib/io.c lib/lib_interface.h | build
	$(CC) $(CFLAGS) -c $< -o $@



build/modz.elf: $(OBJECTS) kernel/linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJECTS)

# bootstrap and configure the pinned Limine source
build/limine-configured: dependencies/limine/configure.ac | build
	cd $(LIMINE_DIR) && ./bootstrap
	cd $(LIMINE_DIR) && \
		CC_FOR_TARGET=gcc \
		LD_FOR_TARGET=ld \
		OBJCOPY_FOR_TARGET=objcopy \
		OBJDUMP_FOR_TARGET=objdump \
		READELF_FOR_TARGET=readelf \
		./configure \
			--enable-bios \
			--enable-bios-cd \
			--enable-uefi-x86-64 \
			--enable-uefi-cd
	touch $@

# build Limine's BIOS, UEFI and host utility components
limine: build/limine-configured
	$(MAKE) -C $(LIMINE_DIR) all

# create a bootable ISO containing the kernel and Limine
build/modz.iso: build/modz.elf boot/limine.conf limine | build
	mkdir -p build/iso_root/boot/limine
	mkdir -p build/iso_root/EFI/BOOT

	cp build/modz.elf build/iso_root/boot/modz.elf
	cp boot/limine.conf build/iso_root/boot/limine/limine.conf

	cp $(LIMINE_BIN)/limine-bios.sys build/iso_root/boot/limine/
	cp $(LIMINE_BIN)/limine-bios-cd.bin build/iso_root/boot/limine/
	cp $(LIMINE_BIN)/limine-uefi-cd.bin build/iso_root/boot/limine/
	cp $(LIMINE_BIN)/BOOTX64.EFI build/iso_root/EFI/BOOT/

	xorriso -as mkisofs \
		-R -r -J \
		-b boot/limine/limine-bios-cd.bin \
		-no-emul-boot \
		-boot-load-size 4 \
		-boot-info-table \
		-hfsplus \
		-apm-block-size 2048 \
		--efi-boot boot/limine/limine-uefi-cd.bin \
		-efi-boot-part \
		--efi-boot-image \
		--protective-msdos-label \
		build/iso_root \
		-o build/modz.iso

	$(LIMINE_BIN)/limine bios-install build/modz.iso

iso: build/modz.iso

# build the ISO first, then launch it in QEMU
run: iso
	$(QEMU) -M q35 -m 2G -cdrom build/modz.iso -boot d

# remove generated project files, preserving Limine's source and build
clean:
	rm -rf build
