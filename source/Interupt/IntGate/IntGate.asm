%ifndef __INT_GATE_ASM__
%define __INT_GATE_ASM__

[bits 32]
%define ERRNO_UNDEFINED push dword 0
%define ERRNO_DEFINED nop

extern VTextPutString
%define quote(&content) content
global g_dwIntProcAddr
global g_dwIntProcCnt

g_dwIntProcCnt: dd 33
g_dwIntProcAddr: dd IntProcAddrArray
%macro IntProc 2
section INT_PROC
    %ifndef ONCE
    %define ONCE
    IntProcAddrArray:
    %endif
        dd IntProc_%1
section INT_HANDLER
    IntProc_%1:
        %2
        add esp, 4 ; 跳过 ERRNO
        push dword 0b0000_1010
        push dword INT_MSG_%1
        call VTextPutString
        add esp, 4 * 2
        mov al, 0x20 ; EOI
        out 0xA0, al
        out 0x20, al
        iret
section INT_MSG
    INT_MSG_%1 db "Interupt ", quote(%1), ".", 0x0d, 0x0a, 0x00
%endmacro

IntProc 0x00, ERRNO_UNDEFINED
IntProc 0x01, ERRNO_UNDEFINED
IntProc 0x02, ERRNO_UNDEFINED
IntProc 0x03, ERRNO_UNDEFINED
IntProc 0x04, ERRNO_UNDEFINED
IntProc 0x05, ERRNO_UNDEFINED
IntProc 0x06, ERRNO_UNDEFINED
IntProc 0x07, ERRNO_UNDEFINED
IntProc 0x08, ERRNO_UNDEFINED
IntProc 0x09, ERRNO_UNDEFINED
IntProc 0x0A, ERRNO_UNDEFINED
IntProc 0x0B, ERRNO_UNDEFINED
IntProc 0x0C, ERRNO_UNDEFINED
IntProc 0x0D, ERRNO_UNDEFINED
IntProc 0x0E, ERRNO_UNDEFINED
IntProc 0x0F, ERRNO_UNDEFINED
IntProc 0x10, ERRNO_UNDEFINED
IntProc 0x11, ERRNO_UNDEFINED
IntProc 0x12, ERRNO_UNDEFINED
IntProc 0x13, ERRNO_UNDEFINED
IntProc 0x14, ERRNO_UNDEFINED
IntProc 0x15, ERRNO_UNDEFINED
IntProc 0x16, ERRNO_UNDEFINED
IntProc 0x17, ERRNO_UNDEFINED
IntProc 0x18, ERRNO_UNDEFINED
IntProc 0x19, ERRNO_UNDEFINED
IntProc 0x1A, ERRNO_UNDEFINED
IntProc 0x1B, ERRNO_UNDEFINED
IntProc 0x1C, ERRNO_UNDEFINED
IntProc 0x1D, ERRNO_UNDEFINED
IntProc 0x1E, ERRNO_DEFINED
IntProc 0x1F, ERRNO_UNDEFINED
IntProc 0x20, ERRNO_UNDEFINED



%endif