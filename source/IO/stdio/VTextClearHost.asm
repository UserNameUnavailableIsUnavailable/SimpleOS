%ifndef _asm_VTextClearHost_
%define _asm_VTextClearHost_
%include "Memory/Segment.S"
[global asm_VTextClearHost]
[bits 32]
; 清空显存（Text Mode）
; void __cdecl asm_VTextClearHost(void)
asm_VTextClearHost:
    pusha
    push gs
    mov ax, SEGMENT_VTEXT
    mov gs, ax
    mov esi, 0
asm_VTextClearHost.Loop:
    mov word [gs:esi], 0b0000_1111_0010_0000 ; 黑色空格字符，注意每次只能写入一个字，不能一次性写入 DWORD
    add esi, 2
    cmp esi, 32768
    jb asm_VTextClearHost.Loop
asm_VTextClearHost.Done
    pop gs
    popa
    ret
%endif