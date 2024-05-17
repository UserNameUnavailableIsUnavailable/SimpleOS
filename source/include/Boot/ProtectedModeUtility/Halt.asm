%ifndef BOOT_PROTECTEDMODEUTILITY_HALT
%define BOOT_PROTECTEDMODEUTILITY_HALT
bits 32
Boot.ProtectedModeUtility.Halt:
    hlt
    jmp Boot.ProtectedModeUtility.Halt
%endif