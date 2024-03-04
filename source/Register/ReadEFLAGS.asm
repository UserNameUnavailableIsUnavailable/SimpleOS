%ifndef __READ_EFLAGS_ASM__
%define __READ_EFLAGS_ASM__

; DWORD __cdecl ReadEFLAGS(void)
global ReadEFLAGS
ReadEFLAGS:
    pushf
    mov eax, [esp]
    add esp, 4
    ret
%endif