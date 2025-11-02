# ProOS x86 - Professional Operating System

A professional-grade 32-bit x86 operating system built from scratch, demonstrating advanced OS development concepts.

## 🚀 Major Upgrades from Basic OS

### Architecture Improvements
- **Multi-stage Bootloader**: Separated stage1 (512 bytes) and stage2 (2.5KB) bootloaders
- **32-bit Protected Mode**: Full transition from 16-bit real mode to 32-bit protected mode
- **GDT (Global Descriptor Table)**: Proper memory segmentation with code and data segments
- **IDT (Interrupt Descriptor Table)**: Complete interrupt handling framework with 256 entries
- **Paging**: Identity-mapped paging for memory protection

### Kernel Features
- **C Language Support**: Kernel written in C for better maintainability
- **Modular Design**: Separated drivers, libraries, and kernel modules
- **Memory Management**:
  - Dynamic memory allocation (kmalloc/kfree)
  - 4MB heap at 0x100000
  - First-fit allocator with block splitting and coalescing
  - Paging support with identity mapping

### Hardware Drivers
- **VGA Driver**:
  - Advanced text mode with 80x25 display
  - Full color support (16 foreground, 16 background colors)
  - Automatic scrolling
  - Hardware cursor management
  - Formatted output (decimal, hexadecimal)

- **Keyboard Driver**:
  - PS/2 keyboard support
  - Interrupt-driven input (IRQ1)
  - 256-byte circular buffer
  - Shift, Ctrl, Alt key support
  - Complete scancode to ASCII mapping

- **Timer (PIT) Driver**:
  - Programmable Interval Timer at 100Hz
  - System uptime tracking
  - Timing functions for delays

### User Interface
- **Professional Command Shell**:
  - Multiple commands (9+ commands)
  - Command history
  - Colored output
  - Professional UI with borders and formatting

### Available Commands
- `help` - Display command reference
- `clear` - Clear the screen
- `info` - System information
- `time` - Display system uptime
- `mem` - Memory information
- `echo <text>` - Echo text to screen
- `color` - Color output test
- `reboot` - Reboot the system
- `about` - About ProOS

## 📁 Project Structure

```
ProOS/
├── src/
│   ├── boot/
│   │   ├── stage1.asm       # First bootloader (512 bytes)
│   │   └── stage2.asm       # Second bootloader (enables protected mode)
│   ├── kernel/
│   │   ├── kernel_entry.asm # Kernel entry point
│   │   ├── kernel.c         # Main kernel
│   │   ├── idt.c           # Interrupt handling
│   │   ├── idt_asm.asm     # IDT assembly stubs
│   │   ├── memory.c        # Memory management
│   │   └── shell.c         # Command shell
│   ├── drivers/
│   │   ├── vga.c           # VGA text mode driver
│   │   ├── keyboard.c      # Keyboard driver
│   │   └── timer.c         # PIT timer driver
│   ├── lib/
│   │   ├── string.c        # String utilities
│   │   └── ports.c         # Port I/O functions
│   └── include/
│       └── *.h             # Header files
├── build/
│   └── proos.img           # Bootable OS image (1.44MB)
├── Makefile                # Build system
└── linker.ld              # Linker script

Total: 15 source files, ~2000 lines of code
```

## 🛠️ Build Instructions

### Prerequisites
- `nasm` - Netwide Assembler
- `gcc` - GNU C Compiler with 32-bit support
- `ld` - GNU Linker
- `make` - GNU Make
- `qemu-system-i386` - For testing (optional)

### On Ubuntu/Debian:
```bash
sudo apt-get install nasm gcc gcc-multilib make qemu-system-x86
```

### Building the OS:
```bash
make clean      # Clean build artifacts
make all        # Build complete OS
make info       # Display build information
```

### Build Artifacts:
- `build/stage1.bin` - Stage 1 bootloader (512 bytes)
- `build/stage2.bin` - Stage 2 bootloader (2560 bytes)
- `build/kernel.bin` - Kernel binary (~24KB)
- `build/proos.img` - Complete bootable OS image (1.44MB floppy)

## 🚀 Running the OS

### In QEMU:
```bash
make run
# or manually:
qemu-system-i386 -drive file=build/proos.img,format=raw
```

### In VirtualBox/VMware:
1. Create a new VM (32-bit Linux or Other)
2. Mount `build/proos.img` as a floppy disk
3. Boot from floppy

### On Real Hardware:
```bash
# Write to USB drive (DANGEROUS - REPLACE /dev/sdX with your device)
sudo dd if=build/proos.img of=/dev/sdX bs=512
```

## 📊 Technical Specifications

### Memory Layout
```
0x00000000 - 0x000003FF   : Real Mode IVT
0x00000400 - 0x000004FF   : BIOS Data Area
0x00000500 - 0x00007BFF   : Free (30KB)
0x00007C00 - 0x00007DFF   : Stage 1 Bootloader (512 bytes)
0x00007E00 - 0x00008DFF   : Stage 2 Bootloader (2.5KB)
0x00008E00 - 0x0008FFFF   : Free (~548KB)
0x00090000 - 0x0009FFFF   : Stack (64KB)
0x000A0000 - 0x000BFFFF   : Video Memory
0x000C0000 - 0x000FFFFF   : BIOS
0x00100000 - 0x004FFFFF   : Kernel Heap (4MB)
0x00010000 - 0x000XXXXX   : Kernel Code & Data (~24KB)
```

### Interrupt Layout
```
INT 0x00-0x1F : CPU Exceptions
INT 0x20      : Timer (PIT, IRQ0)
INT 0x21      : Keyboard (PS/2, IRQ1)
INT 0x22-0x2F : Hardware IRQs (IRQ2-15)
```

### Features Matrix

| Feature | Basic OS | ProOS | Improvement |
|---------|----------|-------|-------------|
| Boot Mode | 16-bit Real | 32-bit Protected | ✅ Modern |
| Bootloader | Single stage | Multi-stage | ✅ Flexible |
| Language | Assembly only | C + Assembly | ✅ Maintainable |
| Memory Mgmt | Static only | Dynamic + Paging | ✅ Advanced |
| Interrupts | BIOS only | IDT with handlers | ✅ Professional |
| Display | Basic BIOS | VGA driver + colors | ✅ Enhanced |
| Input | Polling | Interrupt-driven | ✅ Efficient |
| Commands | 1 (clear) | 9+ commands | ✅ Feature-rich |
| Code Size | 143 lines | ~2000 lines | ✅ Comprehensive |

## 🎯 Key Achievements

### System Programming
- ✅ Multi-stage boot process
- ✅ Mode switching (Real → Protected)
- ✅ GDT configuration
- ✅ IDT with 48 interrupt handlers
- ✅ PIC remapping and management

### Memory Management
- ✅ Dynamic memory allocation
- ✅ Block-based allocator
- ✅ Memory coalescing
- ✅ Paging with identity mapping
- ✅ 4MB managed heap

### Hardware Programming
- ✅ Direct VGA memory access
- ✅ Port I/O operations
- ✅ Keyboard controller (8042)
- ✅ Timer programming (PIT 8253)
- ✅ Interrupt controllers (PIC 8259)

### Software Engineering
- ✅ Modular architecture
- ✅ Separation of concerns
- ✅ Professional build system
- ✅ Header-based organization
- ✅ Cross-language integration (C + ASM)

## 🔧 Development Tools

### Debugging
```bash
# Run with GDB debugging support
qemu-system-i386 -drive file=build/proos.img,format=raw -s -S

# In another terminal:
gdb
(gdb) target remote localhost:1234
(gdb) set architecture i386
(gdb) symbol-file build/kernel.bin
(gdb) break kernel_main
(gdb) continue
```

### Disassembly
```bash
# Disassemble kernel
objdump -D -b binary -m i386 -M intel build/kernel.bin | less

# Disassemble bootloaders
ndisasm -b 16 build/stage1.bin | less
ndisasm -b 16 build/stage2.bin | less
```

## 📚 Learning Resources

### Concepts Demonstrated
1. **x86 Assembly**: NASM syntax, real mode, protected mode
2. **Bootloaders**: BIOS boot process, disk loading
3. **Protected Mode**: Segmentation, GDT, privilege levels
4. **Interrupts**: IDT, ISRs, IRQs, PIC programming
5. **Hardware**: VGA, keyboard, timer, port I/O
6. **Memory**: Allocation algorithms, paging, virtual memory
7. **C Freestanding**: Kernel-level C programming
8. **Build Systems**: Makefiles, linker scripts, multi-stage builds

### References
- Intel 80386 Programmer's Reference Manual
- OS Dev Wiki (wiki.osdev.org)
- x86 Instruction Set Reference
- VGA Programming Documentation
- PIT/PIC/PS2 Controller Specs

## 🐛 Known Limitations

- Single CPU/core support only
- No multitasking/processes
- No file system support
- Limited to 4GB memory (32-bit)
- No network support
- No USB support
- Text mode only (no graphics)

## 🔮 Future Enhancements

- [ ] Multitasking with round-robin scheduling
- [ ] FAT12/16 file system support
- [ ] ELF binary loading
- [ ] System call interface (int 0x80)
- [ ] User mode support (ring 3)
- [ ] Virtual file system (VFS)
- [ ] Advanced memory management (demand paging)
- [ ] VESA graphics mode
- [ ] Network stack (basic)
- [ ] SMP support

## 📝 License

Educational project - Free to use and modify for learning purposes.

## 👨‍💻 Author

Upgraded from Basic OS to ProOS - A demonstration of professional operating system development.

---

**ProOS v1.0** - From Basic to Professional! 🚀
