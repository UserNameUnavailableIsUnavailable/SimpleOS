%ifndef BOOT_REALMODEUTILITIES_HALT_ASM
%define BOOT_REALMODEUTILITIES_HALT_ASM
[bits 16]
Boot.RealModeUtilities.Halt:
    hlt
    jmp Boot.RealModeUtilities.Halt
%endif