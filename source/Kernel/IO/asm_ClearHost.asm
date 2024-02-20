%ifndef _asm_ClearHost_
%define _asm_ClearHost_
%include "Kernel/Memory/Segment.S"
[global asm_ClearHost]
; 清空显存（Text Mode）
; void ClearHost(void)
asm_ClearHost:
    pusha
    push gs
    mov ax, SEGMENT_VTEXT
    mov gs, ax
    mov esi, 0
asm_ClearHost.Loop:
    mov dword [gs:esi], 0b0000_1111_0010_0000_0000_1111_0010_0000 ; 两个黑色空格字符
    add esi, 4
    cmp esi, 32768
    jb asm_ClearHost.Loop
asm_ClearHost.Done
    pop gs
    popa
    ret
%endif