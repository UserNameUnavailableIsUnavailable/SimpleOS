%ifndef BOOT_REALMODEUTILITY_HALT_ASM
%define BOOT_REALMODEUTILITY_HALT_ASM
bits 16
Boot.RealModeUtility.Halt:
    hlt
    jmp Boot.RealModeUtility.Halt
%endif