AS      = riscv64-unknown-elf-as
CC      = riscv64-unknown-elf-gcc
LD      = riscv64-unknown-elf-ld
OBJCOPY = riscv64-unknown-elf-objcopy
QEMU    = qemu-system-riscv64

CFLAGS  = -mcmodel=medany -ffreestanding -nostdlib -g -Wall
DEPFLAGS = -MMD -MP

OBJS = start.o helper.o helper_c.o trap.o main.o uart.o proc.o trap_c.o user_proc.o proc_wrapper.o

DEPS = $(OBJS:.o=.d)

.PHONY: all run clean

all: kernel

# Assembly files
start.o: start.S
	$(AS) $< -o $@

helper.o: helper.S
	$(AS) $< -o $@

trap.o: trap.S
	$(AS) $< -o $@

proc_wrapper.o: proc_wrapper.S
	$(AS) $< -o $@

# C files
helper_c.o: helper.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

main.o: main.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

uart.o: uart.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

proc.o: proc.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

trap_c.o: trap.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

user_proc.o: user_proc.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

# Link
kernel.elf: $(OBJS) linker.ld
	$(LD) -T linker.ld -o $@ $(OBJS)

# Generate binary
kernel: kernel.elf
	$(OBJCOPY) -O binary $< $@

# Run in QEMU
run: kernel.elf
	$(QEMU) -machine virt -nographic -bios default -kernel kernel.elf -smp 2

# Clean
clean:
	rm -f *.o *.d kernel.elf kernel

-include $(DEPS)