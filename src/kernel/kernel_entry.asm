; Kernel Entry Point
; This is the first code that runs in the kernel
; It sets up the environment and calls the C kernel

[bits 32]
[extern kernel_main]    ; C kernel main function

global _start
_start:
    ; Setup segment registers (should already be done by stage2, but ensure)
    mov ax, 0x10        ; Data segment selector
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000    ; Stack at 0x90000

    ; Call C kernel main
    call kernel_main

    ; If kernel returns, hang
    cli
    hlt
    jmp $
