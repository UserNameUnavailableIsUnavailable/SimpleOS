%ifndef __INT_EXCEPT_ASM__
%define __INT_EXCEPT_ASM__

bits 32
global g_aIntExceptEntrypoint
extern DispatchIntExceptHandler

%define true 1
%define false 0

; %define ALLOW_INT_NESTING sti
; MAKE_INT_EXCEPT_ENTRYPOINT(VEXTOR, HAS_ERROR_CODE, NESTING_ALLOWED)

%macro MAKE_INT_EXCEPT_ENTRYPOINT 3
section .data
%ifndef ONCE
%define ONCE
g_aIntExceptEntrypoint:
%endif
    dd IntExceptEntrypoint%1
section .text
IntExceptEntrypoint%1:
%if %2 = false
    push dword 0 ; 额外压入错误码
%endif
%if %3 = true
    sti ; 允许中断嵌套
%endif
    push dword %1 ; 压入中断向量号
    push ds
    push es
    push fs
    push gs
    push eax
    push ecx
    push edx
    push ebp
    push ebx
    push esi
    push edi
    ; 保存段寄存器，CS 已经由 CPU 保存
    call DispatchIntExceptHandler ; 执行中断处理
    pop edi
    pop esi
    pop ebx
    pop ebp
    pop edx
    pop ecx
    pop eax
    pop gs
    pop fs
    pop es
    pop ds
    add esp, 8 ; 跳过中断向量号和错误码
; 0x20 ~ 0x27 为主片上产生的中断
%if %1 >= 0x20 
    mov al, 0x20 ; 中断结束命令 EOI （End of Interupt）
    ; 0x28 ~ 0x2F 为从片上产生的中断，除了向主片发送 EOI，还需要向从片发送
    %if %1 >= 0x28 
        out 0xa0, al ; Slave Chip
    %endif
    out 0x20, al ; Master Chip
%endif
    iret
%endmacro
; REGISTER_INT_EXCEPT_ENTRYPOINT(VECTOR)

MAKE_INT_EXCEPT_ENTRYPOINT 0x00, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x01, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x02, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x03, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x04, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x05, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x06, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x07, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x08, true, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x09, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x0A, true, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x0B, true, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x0C, true, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x0D, true, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x0E, true, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x0F, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x10, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x11, true, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x12, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x13, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x14, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x15, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x16, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x17, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x18, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x19, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x1A, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x1B, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x1C, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x1D, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x1E, true, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x1F, false, false
MAKE_INT_EXCEPT_ENTRYPOINT 0x20, false, false
%endif