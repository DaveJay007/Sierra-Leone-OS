#!/bin/bash
echo "Building SLeOS..."

# 1. Assemble your bootloader
nasm -f elf32 boot.asm -o boot.o

# 2. Compile your new C kernel using your Mac's cross-compiler
i686-elf-gcc -c kernel.c -o kernel.o -ffreestanding -O2

# 3. Link them together using your cross-linker
i686-elf-ld -T linker.ld -o sleos.elf boot.o kernel.o

echo "Build done. Booting now..."

# 4. Launch QEMU
qemu-system-x86_64 -kernel sleos.elf