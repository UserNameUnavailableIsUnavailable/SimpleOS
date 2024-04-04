%ifndef _asm_VTextPutChar_
%define _asm_VTextPutChar_
%include "Memory/Segment.S"
[global asm_VTextPutChar]
[bits 32]
; void __cdecl asm_PutChar(DWORD dwVtextOff, int nChar)
%define dwVtextOff dword [ebp + 8]
%define nChar dword [ebp + 12]
asm_VTextPutChar:
    push ebp
    mov ebp, esp
    push gs
    push eax
    push ebx

    mov ax, SEGMENT_VTEXT
    mov gs, ax

    mov ebx, dwVtextOff
    mov eax, nChar
    ; or ax, 0b0000_1111_0000_0000 ; 设置字符属性为黑底白字
    mov [gs:ebx], ax ; 写入显存

    pop ebx
    pop eax
    pop gs
    pop ebp
    ret

%endif