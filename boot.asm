; boot.asm
[org 0x7c00]

KERNEL_OFFSET equ 0x1000
%ifndef KERNEL_SECTORS
KERNEL_SECTORS equ 33
%endif

mov [BOOT_DRIVE], dl

mov bp, 0x9000
mov sp, bp

call load_kernel
call switch_to_pm

jmp $

%include "disk.asm"
%include "gdt.asm"

[bits 16]
load_kernel:
    mov bx, KERNEL_OFFSET
    mov dh, KERNEL_SECTORS
    mov dl, [BOOT_DRIVE]
    call disk_load
    ret

[bits 16]
switch_to_pm:
    cli
    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 0x1
    mov cr0, eax
    jmp CODE_SEG:init_pm

BOOT_DRIVE db 0

[bits 32]
init_pm:
    mov ax, DATA_SEG
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov ebp, 0x90000
    mov esp, ebp

    mov eax, KERNEL_OFFSET
    call eax
    jmp $

times 510-($-$$) db 0
dw 0xaa55