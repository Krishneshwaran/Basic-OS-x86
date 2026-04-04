# ProOS Quick Start Guide

## 🚀 Get Started in 5 Minutes

### Step 1: Install Dependencies
```bash
# Ubuntu/Debian
sudo apt-get install nasm gcc gcc-multilib make qemu-system-x86

# Arch Linux
sudo pacman -S nasm gcc make qemu-system-x86

# Fedora/RHEL
sudo dnf install nasm gcc glibc-devel.i686 make qemu-system-x86
```

### Step 2: Build the OS
```bash
cd Basic-OS-x86
make clean
make all
```

You should see:
```
✓ Stage 1 bootloader built (512 bytes)
✓ Stage 2 bootloader built (2560 bytes)
✓ Kernel compiled (~24KB)
✓ OS image created: build/proos.img (1.44MB)
```

### Step 3: Run the OS
```bash
make run
```

Or manually:
```bash
qemu-system-i386 -drive file=build/proos.img,format=raw
```

### Step 4: Try Commands
Once ProOS boots, try these commands:
```
ProOS > help        # Show all commands
ProOS > info        # System information
ProOS > color       # Test colors
ProOS > time        # Show uptime
ProOS > mem         # Memory info
ProOS > about       # About ProOS
ProOS > echo Hello  # Echo text
ProOS > clear       # Clear screen
ProOS > reboot      # Reboot (or Ctrl+C to quit QEMU)
```

## 📊 What You'll See

### Boot Sequence (< 2 seconds)
1. **Stage 1**: "ProOS Stage1 Bootloader..."
2. **Stage 2**: "Loading Stage2..." → "Protected mode enabled!"
3. **Kernel**: Initialization messages for IDT, Timer, Keyboard, Memory
4. **Shell**: Welcome screen with ProOS banner

### Welcome Screen
```
╔═══════════════════════════════════════════════════════════════════════════╗
║                                                                           ║
║                        Welcome to ProOS x86 v1.0!                         ║
║                                                                           ║
║                    Professional 32-bit Operating System                   ║
║                                                                           ║
╚═══════════════════════════════════════════════════════════════════════════╝

Type 'help' for available commands.

ProOS > _
```

## 🎓 What Makes This "Pro"?

### Compared to Basic OS:

| Feature | Basic OS | ProOS |
|---------|----------|-------|
| Lines of Code | 143 | ~2000 |
| Files | 1 | 15+ |
| Languages | ASM only | C + ASM |
| CPU Mode | 16-bit | 32-bit |
| Memory | 64 byte buffer | 4MB heap |
| Interrupts | BIOS only | Full IDT (256 entries) |
| Commands | 1 | 9+ |
| Colors | No | 16 colors |
| Scrolling | No | Yes |
| Drivers | None | VGA, Keyboard, Timer |

## 🛠️ Troubleshooting

### Build Errors

**"nasm: command not found"**
```bash
sudo apt-get install nasm
```

**"error: gcc: multilib not found"**
```bash
sudo apt-get install gcc-multilib
```

**"undefined reference to..."**
- Clean and rebuild: `make clean && make all`

### Runtime Issues

**Black screen on boot**
- Try: `qemu-system-i386 -drive file=build/proos.img,format=raw -nographic`
- Or rebuild with: `make clean && make all`

**Keyboard not working**
- Make sure QEMU window has focus
- Click on QEMU window before typing

**Reboot loops**
- This is normal if there's a kernel panic
- Check error message in red text
- Rebuild and try again

## 📚 Next Steps

### Explore the Code
```bash
# Bootloader (Assembly)
cat src/boot/stage1.asm      # First 512 bytes
cat src/boot/stage2.asm      # Protected mode switch

# Kernel (C)
cat src/kernel/kernel.c      # Main kernel
cat src/kernel/shell.c       # Command shell

# Drivers
cat src/drivers/vga.c        # Display driver
cat src/drivers/keyboard.c   # Input driver
cat src/drivers/timer.c      # Timer driver
```

### Modify and Experiment
```bash
# Add a new command to the shell
vim src/kernel/shell.c

# Change boot messages
vim src/boot/stage1.asm

# Modify colors
vim src/include/vga.h

# Rebuild and test
make clean && make run
```

### Learn More
- Read `README_ProOS.md` for full documentation
- Check `src/include/*.h` for API documentation
- Study memory layout in README
- Understand interrupt handling in `src/kernel/idt.c`

## 🎯 Challenge Yourself

Try these modifications:

1. **Easy**: Change the welcome message colors
2. **Medium**: Add a new command to calculate something
3. **Hard**: Implement a simple text editor
4. **Expert**: Add basic process management

## 💡 Tips

- Use `make info` to see build configuration
- Use `make clean` before reporting issues
- Keep backups before major changes
- Test in QEMU before real hardware
- Read error messages carefully

## 🆘 Get Help

- Check `README_ProOS.md` for detailed docs
- Review the code comments
- Study OSDev Wiki: wiki.osdev.org
- Understand x86 architecture first

---

**Happy OS Development! 🚀**
