%ifndef BOOT_PROTECTEDMODEUTILITIES_HALT_ASM
%define BOOT_PROTECTEDMODEUTILITIES_HALT_ASM
[bits 32]
Boot.ProtectedModeUtilities.Halt:
    hlt
    jmp Boot.ProtectedModeUtilities.Halt
%endif