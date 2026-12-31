AS      = riscv64-unknown-elf-as
CC      = riscv64-unknown-elf-gcc
LD      = riscv64-unknown-elf-ld
OBJCOPY = riscv64-unknown-elf-objcopy
QEMU    = qemu-system-riscv64

BUILD   = build
ELF     = $(BUILD)/kernel.elf
BIN     = $(BUILD)/kernel.bin

# -I lets #include "x.h" find headers in kernel/ and user/
CFLAGS  = -mcmodel=medany -ffreestanding -nostdlib -g -Wall -I kernel -I user
DEPFLAGS = -MMD -MP

OBJS = $(BUILD)/start.o $(BUILD)/helper.o $(BUILD)/helper_c.o \
       $(BUILD)/trap.o $(BUILD)/main.o $(BUILD)/uart.o $(BUILD)/proc.o \
       $(BUILD)/trap_c.o $(BUILD)/user_proc.o $(BUILD)/proc_wrapper.o \
	   $(BUILD)/spinlock.o

DEPS = $(OBJS:.o=.d)

.PHONY: all run clean

all: $(BIN)

$(BUILD):
	mkdir -p $@

# Assembly files
$(BUILD)/start.o: kernel/start.S | $(BUILD)
	$(AS) $< -o $@

$(BUILD)/trap.o: kernel/trap.S | $(BUILD)
	$(AS) $< -o $@

$(BUILD)/helper.o: user/helper.S | $(BUILD)
	$(AS) $< -o $@

$(BUILD)/proc_wrapper.o: user/proc_wrapper.S | $(BUILD)
	$(AS) $< -o $@

# C files
$(BUILD)/helper_c.o: user/helper.c | $(BUILD)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD)/main.o: kernel/main.c | $(BUILD)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD)/uart.o: kernel/uart.c | $(BUILD)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD)/proc.o: kernel/proc.c | $(BUILD)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD)/trap_c.o: kernel/trap.c | $(BUILD)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD)/user_proc.o: user/user_proc.c | $(BUILD)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD)/spinlock.o: kernel/spinlock.c | $(BUILD)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

# Link
$(ELF): $(OBJS) kernel/linker.ld
	$(LD) -T kernel/linker.ld -o $@ $(OBJS)

# Generate binary
$(BIN): $(ELF)
	$(OBJCOPY) -O binary $< $@

# Run in QEMU
run: $(ELF)
	$(QEMU) -machine virt -nographic -bios default -kernel $(ELF) -smp 2

# Clean
clean:
	rm -rf $(BUILD) *.o *.d kernel.elf

-include $(DEPS)