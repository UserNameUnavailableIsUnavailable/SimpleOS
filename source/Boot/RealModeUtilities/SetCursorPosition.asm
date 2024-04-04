%ifndef BOOT_REALMODEUTILITIES_SETCURSORPOSITION_ASM
%define BOOT_REALMODEUTILITIES_SETCURSORPOSITION_ASM
; SetCursorPosition(unsigned short page_number, unsigned short position)
; @param 指针位置，高字节表示行，低字节表示列
[bits 16]
Boot.RealModeUtilities.SetCursorPosition:
Boot.RealModeUtilities.SetCursorPosition.Initialize:
    pusha
    mov bp, sp
    mov ah, 0x02
    mov bh, [bp + 18] ; 页号
    mov dx, [bp + 20] ; 位置
Boot.RealModeUtilities.SetCursorPosition.Set:
    int 0x10
Boot.RealModeUtilities.SetCursorPosition.Return:
    popa
    ret
%endif