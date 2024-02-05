%ifndef PRINT_TEXT_ASM
%define PRINT_TEXT_ASM
%include "bootloader/Segmentation.S"
; 在保护模式下使用
; 以同一种颜色打印字符
; Graphics.PrintText(void* pBuf, const unsigned char* pStr, unsigned DWORD dwColor)
[bits 32]
Graphics.PrintText:
    push ebp
    mov ebp, esp ; 栈底
    push eax ; 保存字符和颜色
    push gs ; 段选择子
    push ebx ; 显存地址
    push esi ; 字符地址
    mov ax, SEGMENT_SELECTOR_GRAPHIC_TEXT_MODE
    mov gs, ax
    mov ah, [ebp + 16] ; 高位保存颜色
    mov esi, [ebp + 12] ; 字符串首地址
    mov ebx, [ebp + 8] ; 显存地址
Graphics.PrintText.NextChar:
    mov al, [esi] ; 取出一个字符
    inc esi
    cmp al, 0x00 ; 是否为 NUL 字符
    je Graphics.PrintText.Finish
    mov [gs:ebx], ax ; 写入显存单元
    add ebx, 2
    jmp Graphics.PrintText.NextChar
Graphics.PrintText.Finish:
    pop esi
    pop ebx
    pop gs
    pop eax
    pop ebp
    ret
%endif