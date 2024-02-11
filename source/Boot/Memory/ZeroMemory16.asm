%ifndef BOOT_MEMORY_ZEROMEMORY16_ASM
%define BOOT_MEMORY_ZEROMEMORY16_ASM
[bits 16]
; ZeroMemory16(LPVOID pBase, WORD wLength)
%define pBase [bp + 18]
%define wLength [bp + 20]
Boot.Memory.ZeroMemory16:
Boot.Memory.ZeroMemory16.Initialize:
    pusha
    mov bp, sp
    mov si, pBase
    mov cx, wLength
Boot.Memory.ZeroMemory16.Loop:
    mov byte [si], 0
    inc si
    loop Boot.Memory.ZeroMemory16.Loop
Boot.Memory.ZeroMemory16.Return:
    popa
    ret
%undef pBase
%undef wLength
%endif