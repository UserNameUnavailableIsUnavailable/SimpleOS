%ifndef _asm_VTextClear_
%define _asm_VTextClear_
%include "Memory/Segment.S"
[global asm_VTextClear]
[bits 32]
; 清空显存（Text Mode）
; void asm_VTextClear(void)
asm_VTextClear:
    pusha
    push gs
    mov ax, SEGMENT_VTEXT
    mov gs, ax
    mov esi, 0
asm_VTextClear.Loop:
    mov word [gs:esi], 0b0000_1111_0010_0000 ; 黑色空格字符，注意每次只能写入一个字，不能一次性写入 DWORD
    add esi, 2
    cmp esi, 32768
    jb asm_VTextClear.Loop
asm_VTextClear.Done
    pop gs
    popa
    ret
%endif