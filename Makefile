AS      = riscv64-unknown-elf-as
CC      = riscv64-unknown-elf-gcc
LD      = riscv64-unknown-elf-ld
OBJCOPY = riscv64-unknown-elf-objcopy
QEMU    = qemu-system-riscv64

CFLAGS  = -mcmodel=medany -ffreestanding -nostdlib -g -Wall

OBJS = start.o main.o uart.o proc.o

.PHONY: all run clean

all: kernel

start.o: start.S
	$(AS) $< -o $@

main.o: main.c uart.h proc.h riscv.h
	$(CC) $(CFLAGS) -c $< -o $@

uart.o: uart.c uart.h riscv.h
	$(CC) $(CFLAGS) -c $< -o $@

proc.o: proc.c proc.h riscv.h
	$(CC) $(CFLAGS) -c $< -o $@

kernel.elf: $(OBJS) linker.ld
	$(LD) -T linker.ld -o $@ $(OBJS)

kernel: kernel.elf
	$(OBJCOPY) -O binary $< $@

run: kernel.elf
	$(QEMU) -machine virt -nographic -bios default -kernel kernel.elf

clean:
	rm -f *.o kernel.elf kernel