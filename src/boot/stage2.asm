; Stage 2 Bootloader - Pro OS
; Loaded by stage1 at 0x7E00
; Responsibilities:
; 1. Enable A20 line
; 2. Load kernel from disk
; 3. Setup GDT
; 4. Switch to 32-bit protected mode
; 5. Jump to kernel

[org 0x7E00]
[bits 16]

stage2_start:
    ; Print stage2 message
    mov si, msg_stage2_start
    call print_string_16

    ; Enable A20 line for accessing memory above 1MB
    call enable_a20

    ; Load kernel from disk (starting at sector 7, load to 0x10000)
    mov si, msg_load_kernel
    call print_string_16

    mov bx, 0x1000        ; Load kernel at 0x1000:0x0000 = 0x10000
    mov es, bx
    xor bx, bx
    mov dh, 20            ; Read 20 sectors (10KB kernel)
    ; DL should still contain boot drive from BIOS
    mov cl, 7             ; Start from sector 7
    call disk_load_16

    ; Setup GDT
    cli                   ; Disable interrupts
    lgdt [gdt_descriptor] ; Load GDT

    ; Switch to protected mode
    mov eax, cr0
    or eax, 1             ; Set PE (Protection Enable) bit
    mov cr0, eax

    ; Far jump to flush pipeline and switch to 32-bit code
    jmp CODE_SEG:protected_mode_start

;=============================================================================
; 16-bit Functions
;=============================================================================

print_string_16:
    pusha
    mov ah, 0x0E
.loop:
    lodsb
    test al, al
    jz .done
    int 0x10
    jmp .loop
.done:
    popa
    ret

disk_load_16:
    pusha
    push dx

    mov ah, 0x02          ; BIOS read sector
    mov al, dh            ; Number of sectors
    mov ch, 0             ; Cylinder 0
    ; CL already set by caller
    mov dh, 0             ; Head 0
    ; DL already set by caller
    ; ES:BX already set by caller

    int 0x13
    jc .disk_error

    pop dx
    cmp al, dh
    jne .disk_error

    popa
    ret

.disk_error:
    mov si, msg_disk_error
    call print_string_16
    jmp $

;=============================================================================
; Enable A20 Line
;=============================================================================
enable_a20:
    pusha

    ; Try BIOS method first
    mov ax, 0x2401
    int 0x15
    jnc .done             ; If no carry, A20 enabled successfully

    ; Try keyboard controller method
    call .wait_input
    mov al, 0xAD
    out 0x64, al          ; Disable keyboard

    call .wait_input
    mov al, 0xD0
    out 0x64, al          ; Read output port

    call .wait_output
    in al, 0x60
    push ax

    call .wait_input
    mov al, 0xD1
    out 0x64, al          ; Write output port

    call .wait_input
    pop ax
    or al, 2              ; Set A20 bit
    out 0x60, al

    call .wait_input
    mov al, 0xAE
    out 0x64, al          ; Enable keyboard

    call .wait_input

.done:
    popa
    ret

.wait_input:
    in al, 0x64
    test al, 2
    jnz .wait_input
    ret

.wait_output:
    in al, 0x64
    test al, 1
    jz .wait_output
    ret

;=============================================================================
; Global Descriptor Table (GDT)
;=============================================================================
gdt_start:

; Null descriptor (required)
gdt_null:
    dd 0x0
    dd 0x0

; Code segment descriptor
gdt_code:
    dw 0xFFFF             ; Limit (bits 0-15)
    dw 0x0                ; Base (bits 0-15)
    db 0x0                ; Base (bits 16-23)
    db 10011010b          ; Access: present, ring 0, code, executable, readable
    db 11001111b          ; Flags: 4KB granularity, 32-bit | Limit (bits 16-19)
    db 0x0                ; Base (bits 24-31)

; Data segment descriptor
gdt_data:
    dw 0xFFFF             ; Limit (bits 0-15)
    dw 0x0                ; Base (bits 0-15)
    db 0x0                ; Base (bits 16-23)
    db 10010010b          ; Access: present, ring 0, data, writable
    db 11001111b          ; Flags: 4KB granularity, 32-bit | Limit (bits 16-19)
    db 0x0                ; Base (bits 24-31)

gdt_end:

; GDT descriptor
gdt_descriptor:
    dw gdt_end - gdt_start - 1  ; Size
    dd gdt_start                 ; Address

; Segment selectors
CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start

;=============================================================================
; 32-bit Protected Mode Code
;=============================================================================
[bits 32]

protected_mode_start:
    ; Setup segment registers for protected mode
    mov ax, DATA_SEG
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000      ; Setup stack at 0x90000

    ; Print message in protected mode
    mov ebx, msg_protected_mode
    call print_string_32

    ; Jump to kernel at 0x10000
    call 0x10000

    ; Should never return, but if it does, hang
    jmp $

;=============================================================================
; 32-bit print function (writes directly to VGA memory)
;=============================================================================
print_string_32:
    pusha
    mov edx, 0xB8000      ; VGA text memory

.loop:
    mov al, [ebx]         ; Get character
    mov ah, 0x0F          ; White on black

    cmp al, 0             ; Check for null terminator
    je .done

    mov [edx], ax         ; Write to VGA memory
    add ebx, 1            ; Next character
    add edx, 2            ; Next VGA position

    jmp .loop

.done:
    popa
    ret

;=============================================================================
; Data Section
;=============================================================================
msg_stage2_start: db "Stage2 loaded successfully", 0x0D, 0x0A, 0
msg_load_kernel: db "Loading kernel...", 0x0D, 0x0A, 0
msg_disk_error: db "Stage2 disk error!", 0x0D, 0x0A, 0
msg_protected_mode: db "Protected mode enabled! Jumping to kernel...", 0

; Fill rest of stage2 (we allocated 5 sectors = 2560 bytes)
times 2560-($-$$) db 0
