; ReadSector(LPVOID lpDstBuf, DWORD dwLBA)
%ifndef BOOT_PROTECTEDMODEUTILITY_READSECTOR
%define BOOT_PROTECTEDMODEUTILITY_READSECTOR

%include "Boot/ProtectedModeUtility/ATADisk.S"
%define dwLBA dword [ebp + 40]
%define lpDstBuf dword [ebp + 36]
%define dwRetryTimes dword [ebp - 4]

%define MAX_RETRY_TIMES (9)
%define READ_OPERATION (0x20)
bits 32
Boot.ProtectedModeUtility.ReadSector:
Boot.ProtectedModeUtility.ReadSector.Initialize:
    clc
    cld
    pusha
    mov ebp, esp
    push dword MAX_RETRY_TIMES ; dwRetryTimes = MAX_RETRY_TIMES
    mov eax, dwLBA ; LBA 地址
    ; 读入 1 个扇区
    mov edx, rSectCnt
    mov eax, 1
    out dx, al
    ; 存入 LBA 0~7 位地址
    mov eax, dwLBA
    mov edx, rSectN_LBAlo
    out dx, al
    ; 存入 LBA 8 ~ 15 位地址
    shr eax, 8
    mov edx, rCylo_LBAmid
    out dx, al
    ; 存入 LBA 16 ~ 23 位地址
    shr eax, 8
    mov edx, rCyhi_LBAhi
    out dx, al
    ; 存入 LBA 24 ~ 27 位地址
    shr eax, 8
    mov edx, rDrv_Head
    or al, 0b1110_0000 ; rDrv_Head 设置为 LBA 模式，使用 Primary Disk，因此高四位为 1110
    out dx, al

    cmp dwRetryTimes, 0
    ; 写入读命令
    je Boot.ProtectedModeUtility.ReadSector.Fail ; 次数耗尽，出错
    dec dwRetryTimes
    mov edx, rStatus_Cmd
    mov al, READ_OPERATION
    out dx, al
Boot.ProtectedModeUtility.ReadSector.Check:
    ; dx 保存的端口用于获取磁盘状态
    mov edx, rAltStatus_DevCtrl
    in al, dx
    test al, 0b0010_0001 ; error
    jnz Boot.ProtectedModeUtility.ReadSector.Initialize ; retry
    test al, 0b1000_0000 ; busy
    jnz Boot.ProtectedModeUtility.ReadSector.Check ; keep checking until data ready
    test al, 0b0000_1000 ; data ready
    jnz Boot.ProtectedModeUtility.ReadSector.ReadData
Boot.ProtectedModeUtility.ReadSector.ReadData:
    mov edx, rData ; 数据端口
    mov ecx, 256 ; 256 words
    push edi
    mov edi, lpDstBuf
    ; in ax, dx
    ; mov [edi], ax
    ; add edi, 2
    ; loop Boot.ProtectedModeUtility.ReadSector.ReadDataLoop
    rep insw ; gulp data
    pop edi
Boot.ProtectedModeUtility.ReadSector.Return:
    add esp, 4
    popa
    ret
Boot.ProtectedModeUtility.ReadSector.Fail:
    stc ; 有进位表示出错
    jmp Boot.ProtectedModeUtility.ReadSector.Return
%undef dwLBA
%undef lpDstBuf
%undef dwRetryTimes
%undef MAX_RETRY_TIMES
%undef READ_OPERATION
%endif