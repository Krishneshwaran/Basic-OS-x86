# ProOS Makefile
# Builds a professional 32-bit x86 operating system

# Tools
ASM = nasm
CC = gcc
LD = ld

# Directories
BUILD_DIR = build
SRC_DIR = src
BOOT_DIR = $(SRC_DIR)/boot
KERNEL_DIR = $(SRC_DIR)/kernel
DRIVERS_DIR = $(SRC_DIR)/drivers
LIB_DIR = $(SRC_DIR)/lib
INCLUDE_DIR = $(SRC_DIR)/include

# Flags
ASM_FLAGS = -f elf32
CC_FLAGS = -m32 -ffreestanding -fno-pie -nostdlib -nostdinc -fno-builtin \
           -fno-stack-protector -I$(INCLUDE_DIR) -Wall -Wextra -O2
LD_FLAGS = -m elf_i386 -T linker.ld

# Source files
BOOT_ASM = $(BOOT_DIR)/stage1.asm $(BOOT_DIR)/stage2.asm
KERNEL_ASM = $(KERNEL_DIR)/kernel_entry.asm $(KERNEL_DIR)/idt_asm.asm
KERNEL_C = $(KERNEL_DIR)/kernel.c $(KERNEL_DIR)/idt.c $(KERNEL_DIR)/memory.c $(KERNEL_DIR)/shell.c
DRIVERS_C = $(DRIVERS_DIR)/vga.c $(DRIVERS_DIR)/keyboard.c $(DRIVERS_DIR)/timer.c
LIB_C = $(LIB_DIR)/string.c $(LIB_DIR)/ports.c

# Object files
KERNEL_ASM_OBJ = $(patsubst $(KERNEL_DIR)/%.asm, $(BUILD_DIR)/%.o, $(KERNEL_ASM))
KERNEL_C_OBJ = $(patsubst $(KERNEL_DIR)/%.c, $(BUILD_DIR)/%.o, $(KERNEL_C))
DRIVERS_C_OBJ = $(patsubst $(DRIVERS_DIR)/%.c, $(BUILD_DIR)/%.o, $(DRIVERS_C))
LIB_C_OBJ = $(patsubst $(LIB_DIR)/%.c, $(BUILD_DIR)/%.o, $(LIB_C))

ALL_OBJ = $(KERNEL_ASM_OBJ) $(KERNEL_C_OBJ) $(DRIVERS_C_OBJ) $(LIB_C_OBJ)

# Output files
STAGE1_BIN = $(BUILD_DIR)/stage1.bin
STAGE2_BIN = $(BUILD_DIR)/stage2.bin
KERNEL_BIN = $(BUILD_DIR)/kernel.bin
OS_IMAGE = $(BUILD_DIR)/proos.img

# Default target
all: $(OS_IMAGE)

# Create build directory
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# Build stage1 bootloader
$(STAGE1_BIN): $(BOOT_DIR)/stage1.asm | $(BUILD_DIR)
	$(ASM) -f bin $< -o $@

# Build stage2 bootloader
$(STAGE2_BIN): $(BOOT_DIR)/stage2.asm | $(BUILD_DIR)
	$(ASM) -f bin $< -o $@

# Build kernel assembly objects
$(BUILD_DIR)/%.o: $(KERNEL_DIR)/%.asm | $(BUILD_DIR)
	$(ASM) $(ASM_FLAGS) $< -o $@

# Build kernel C objects
$(BUILD_DIR)/%.o: $(KERNEL_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CC_FLAGS) -c $< -o $@

# Build driver objects
$(BUILD_DIR)/%.o: $(DRIVERS_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CC_FLAGS) -c $< -o $@

# Build library objects
$(BUILD_DIR)/%.o: $(LIB_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CC_FLAGS) -c $< -o $@

# Link kernel
$(KERNEL_BIN): $(ALL_OBJ)
	$(LD) $(LD_FLAGS) -o $@ $^

# Create OS image
$(OS_IMAGE): $(STAGE1_BIN) $(STAGE2_BIN) $(KERNEL_BIN)
	# Create 1.44MB floppy image
	dd if=/dev/zero of=$@ bs=512 count=2880
	# Write stage1 (boot sector)
	dd if=$(STAGE1_BIN) of=$@ conv=notrunc bs=512 count=1
	# Write stage2 (sectors 2-6, 5 sectors)
	dd if=$(STAGE2_BIN) of=$@ conv=notrunc bs=512 seek=1 count=5
	# Write kernel (starting at sector 7)
	dd if=$(KERNEL_BIN) of=$@ conv=notrunc bs=512 seek=6

# Run in QEMU
run: $(OS_IMAGE)
	qemu-system-i386 -drive file=$(OS_IMAGE),format=raw

# Run in QEMU with debugging
debug: $(OS_IMAGE)
	qemu-system-i386 -drive file=$(OS_IMAGE),format=raw -s -S

# Clean build files
clean:
	rm -rf $(BUILD_DIR)

# Print info
info:
	@echo "ProOS Build System"
	@echo "=================="
	@echo "Source files:"
	@echo "  Boot: $(BOOT_ASM)"
	@echo "  Kernel ASM: $(KERNEL_ASM)"
	@echo "  Kernel C: $(KERNEL_C)"
	@echo "  Drivers: $(DRIVERS_C)"
	@echo "  Library: $(LIB_C)"
	@echo ""
	@echo "Build artifacts:"
	@echo "  Stage1: $(STAGE1_BIN)"
	@echo "  Stage2: $(STAGE2_BIN)"
	@echo "  Kernel: $(KERNEL_BIN)"
	@echo "  OS Image: $(OS_IMAGE)"

.PHONY: all run debug clean info
