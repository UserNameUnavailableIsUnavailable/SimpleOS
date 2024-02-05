%ifndef CPU_HALT_ASM
%define CPU_HALT_ASM
CPU_Halt:
    hlt
    jmp CPU_Halt
%endif