; Stage 1 Bootloader - Pro OS
; This is the first 512 bytes loaded by BIOS
; Its job is to load stage2 from disk and jump to it

[org 0x7C00]
[bits 16]

; Boot sector entry point
start:
    ; Save boot drive number (BIOS passes it in DL)
    mov [boot_drive], dl

    ; Initialize segment registers
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00        ; Stack grows downward from bootloader

    ; Display boot message
    mov si, msg_boot
    call print_string

    ; Load stage2 from disk
    ; Stage2 will be loaded at 0x7E00 (right after bootloader)
    mov bx, 0x7E00        ; Destination address
    mov dh, 5             ; Read 5 sectors (2.5KB for stage2)
    mov dl, [boot_drive]  ; Boot drive number (saved by BIOS)
    call disk_load

    ; Jump to stage2
    mov si, msg_stage2
    call print_string
    jmp 0x0000:0x7E00     ; Far jump to stage2

    ; Should never reach here
    jmp $

;=============================================================================
; Function: print_string
; Prints a null-terminated string using BIOS teletype
; Input: SI = pointer to string
;=============================================================================
print_string:
    pusha
    mov ah, 0x0E          ; BIOS teletype function
.loop:
    lodsb                 ; Load byte from SI into AL, increment SI
    test al, al           ; Check for null terminator
    jz .done
    int 0x10              ; BIOS video interrupt
    jmp .loop
.done:
    popa
    ret

;=============================================================================
; Function: disk_load
; Loads sectors from disk using BIOS interrupt 0x13
; Input: BX = destination address
;        DH = number of sectors to read
;        DL = drive number
;=============================================================================
disk_load:
    pusha
    push dx               ; Save number of sectors

    mov ah, 0x02          ; BIOS read sector function
    mov al, dh            ; Number of sectors to read
    mov ch, 0             ; Cylinder 0
    mov cl, 2             ; Start from sector 2 (sector 1 is bootloader)
    mov dh, 0             ; Head 0
    ; DL already contains drive number

    int 0x13              ; BIOS disk interrupt
    jc .disk_error        ; Jump if carry flag set (error)

    pop dx                ; Restore number of sectors
    cmp al, dh            ; Check if all sectors read
    jne .disk_error       ; If not, error occurred

    popa
    ret

.disk_error:
    mov si, msg_disk_error
    call print_string
    jmp $                 ; Hang on error

;=============================================================================
; Data Section
;=============================================================================
boot_drive: db 0          ; Boot drive number (filled by BIOS in DL)
msg_boot: db "ProOS Stage1 Bootloader...", 0x0D, 0x0A, 0
msg_stage2: db "Loading Stage2...", 0x0D, 0x0A, 0
msg_disk_error: db "Disk read error!", 0x0D, 0x0A, 0

;=============================================================================
; Boot sector padding and signature
;=============================================================================
times 510-($-$$) db 0     ; Pad to 510 bytes
dw 0xAA55                 ; Boot signature
