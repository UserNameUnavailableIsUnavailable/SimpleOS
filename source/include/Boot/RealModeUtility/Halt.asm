%ifndef BOOT_REALMODEUTILITY_HALT
%define BOOT_REALMODEUTILITY_HALT
bits 16
Boot.RealModeUtility.Halt:
    hlt
    jmp Boot.RealModeUtility.Halt
%endif