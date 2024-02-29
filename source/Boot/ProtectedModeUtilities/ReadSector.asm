; ReadSector(DWORD dwLBA, LPVOID lpDstBuf)
%ifndef BOOT_PROTECTEDMODEUTILITIES_READSECTOR_ASM
%define BOOT_PROTECTEDMODEUTILITIES_READSECTOR_ASM

%include "Boot/ProtectedModeUtilities/ATADisk.S"



%define dwLBA dword [ebp + 40]
%define lpDstBuf dword [ebp + 36]
%define dwRetryTimes dword [ebp - 4]

%define MAX_RETRY_TIMES (9)
%define READ_OPERATION (0x20)
[bits 32]
Boot.ProtectedModeUtilities.ReadSector:
Boot.ProtectedModeUtilities.ReadSector.Initialize:
    pusha
    clc ; 进位标志清零
    cld
    mov ebp, esp
    mov eax, dwLBA ; LBA 地址
    mov edi, lpDstBuf ; es:edi 指向缓冲区
    push dword MAX_RETRY_TIMES ; 剩余重试次数
    mov edx, rSectCnt
    mov eax, 1 ; 读入 1 个扇区
    out dx, al
    mov eax, dwLBA
    ; 存入 LBA 0~7 位地址
    mov dx, rSectN_LBAlo
    out dx, al
    shr eax, 8
    ; 存入 LBA 8 ~ 15 位地址
    mov dx, rCylo_LBAmid
    out dx, al
    shr eax, 8
    ; 存入 LBA 16 ~ 23 位地址
    mov dx, rCyhi_LBAhi
    out dx, al
    shr eax, 8
    ; 存入 LBA 24 ~ 27 位地址
    mov dx, rDrv_Head
    or al, 0b1110_0000 ; rDrv_Head 设置为 LBA 模式，使用 Primary Disk，因此高四位为 1110
    out dx, al
    ; 写入读命令
    mov dx, rStatus_Cmd
    mov al, READ_OPERATION
    out dx, al
    cmp dwRetryTimes, 0
    je Boot.ProtectedModeUtilities.ReadSector.Fail ; 次数耗尽，出错
    dec dwRetryTimes
Boot.ProtectedModeUtilities.ReadSector.Check:
    ; dx 保存的端口用于获取磁盘状态
    mov dx, rAltStatus_DevCtrl
    in al, dx
    test al, 0b0010_0001 ; error
    jnz Boot.ProtectedModeUtilities.ReadSector.Initialize ; retry
    test al, 0b1000_0000 ; busy
    jnz Boot.ProtectedModeUtilities.ReadSector.Check ; keep checking until data ready
    test al, 0b0000_1000 ; data ready
    jnz Boot.ProtectedModeUtilities.ReadSector.ReadData
Boot.ProtectedModeUtilities.ReadSector.ReadData:
    mov dx, rData ; 数据端口
    mov ecx, 256 ; 256 words
    rep insw
    jmp Boot.ProtectedModeUtilities.ReadSector.Return
Boot.ProtectedModeUtilities.ReadSector.Fail:
    stc ; 有进位表示出错
Boot.ProtectedModeUtilities.ReadSector.Return:
    in al, dx
    ; test al, 0b0100_0000
    ; jnz Boot.ProtectedModeUtilities.ReadSector.Return
    add esp, 4
    popa
    ret


%undef dwLBA
%undef lpDstBuf
%undef dwRetryTimes
%undef MAX_RETRY_TIMES
%undef READ_OPERATION
%endif