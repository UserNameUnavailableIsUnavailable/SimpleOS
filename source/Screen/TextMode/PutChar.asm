%ifndef SCREEN_TEXTMODE_PUTCHAR_ASM
%define SCREEN_TEXTMODE_PUTCHAR_ASM
; PutChar(BYTE bChar)
%define bChar byte [ebp + 12]
global PutChar
PutChar:
    push ebp
    push eax

    mov ebp, esp
    xor eax, eax
    mov ah, 0b0000_1111 ; 黑底白字
    mov al, bChar ; ASCII 字符

    push eax
    call PutCharWithAttr
    add esp, 4
    
    pop eax
    pop ebp
    ret
%undef bChar
%include "Screen/TextMode/PutCharWithAttr.asm"
%endif