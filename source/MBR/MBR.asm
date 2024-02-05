; 以下引导程序参考Microsoft FAT Specification设计

%include "RealModeMemoryLayout.S"
%include "MBR.S"
%include "DiskProperty.S"
org MBR_BASE                      ; 用于定位到MBR
;; FAT文件系统引导扇区（512B）
jmp ReadBootloaderFromDisk                ; 与0x90共同构成BS_jmpBoot字段（JMP即0xeb），跳转到boostrap以进一步启动bootloader
;     db 0x90                       ; BS_jmpBoot字段      offset=0，3字节，根据微软文档描述，对应于x86的跳转指令JMP，后跟一个8位立即数
;     db "SIMPLEOS"                 ; BS_OEMName字段      offset=3，8字节，一般记录格式化改卷的操作系统名称（SIMPLEOS）
;     dw DISK_SECTOR_SIZE           ; BPB_BytsPerSec字段  offset=11，2字节（WORD），每个扇区（sector）大小，设置为512字节
;     db 1                          ; BPB_SecPerClus字段  offset=13，1字节，每个簇的大小（单位为扇区），设置为1个扇区
;     dw 1                          ; BPB_RsvdSecCnt字段  offset=14，1字，保留用于对齐的扇区数量，一般与簇的大小相同
;     db 2                          ; BPB_NumFATs字段     offset=16，1字节，卷中的文件分区表数量，一般取2
;     dw 224                        ; BPB_RootEntCnt字段  offset=17，2字节，详见文档
;     dw 2880                       ; BPB_TotSec16字段    offset=19，2字节，磁盘扇区数目（总扇区数目不超过0x1'0000）
;     db 0xf0                       ; BPB_Media字段       offset=21，1字节，标识存储介质类型，0xf0标识可拔插介质
;     dw 9                          ; BPB_FatSz16字段     offset=22，2字节，一张FAT占用的扇区数目
;     dw 18                         ; BPB_SecPerTrk字段   offset=24，2字节，一条磁道包含的扇区数，用于0x13异常发生时屏蔽坏道
;     dw 2                          ; BPB_NumHeads字段    offset=26，2字节，磁头数
;     dd 0                          ; BPB_HiddSec字段     offset=28，4字节，FAT之前的隐藏分区数，由于不使用分区，故置0
;     dd 0                          ; BPB_TotSec32字段    offset=32，4字节，扇区数，置为0（详见规范）
; ;; FAT12/16卷扩展BPB结构
;     db 0x80                       ; BPB_DrvNum，0x13中断驱动号，只能是0x80或0x00
;     db 0x00                       ; BS_Reserved1，保留
;     db 0x29                       ; BS_BootSig
;     dd 0x12270143                 ; BS_VolID 卷的序列号，将当前日期和时间拼接得到（仅作标识用）
;     db "Simple-OS  "              ; BS_VolLab 卷标，必须占11字节
;     db "FAT12   "                 ; BS_FilSysType 文件系统类型，必须填满8字节
;     times 18 db 0
; 从磁盘中加载 bootloader 到内存中
ReadBootloaderFromDisk:
Initialize:
    mov ax, BOOTLOADER_BASE >> 4
    mov es, ax ; 缓冲区段地址
    xor bx, bx ; 缓冲区偏移量
    xor dx, dx ; DL 表示驱动器号，DH 表示磁头号
    xor ch, ch ; 起始柱面为0号
    mov cl, BOOTLOADER_BEGIN_SECTOR ; 下个待读入扇区为2号，1号扇区即MBR扇区
    xor si, si ; 读取当前扇区失败次数为0
    mov ss, bx
    mov sp, MBR_BASE
ReadSector:
    mov ah, 02 ; 读取磁盘功能
    mov al, 01 ; 读取一个扇区到缓冲区
    int 0x13
    jnc NextSector ; 操作成功，切换到下个扇区
    inc si ; 失败次数增1
    cmp si, MAX_IO_FAILURE_TIMES
    je ReadBootloaderError
ResetDiskAndRetry:
    mov ah, 0x0d ; 复位磁盘
    int 0x13
    jmp ReadSector ; 重试读取扇区
NextSector:
    xor si, si ; 失败次数清零
    inc cl ; 下个待读取扇区
    mov ax, es
    add ax, SECTOR_SIZE >> 4
    mov es, ax ; 段后移512字节
NextSurface:
    cmp cl, SECTORS_PER_TRACK ; 检查是否已经读完一张盘面
    jbe ReadSector ; 继续读取当前盘面的扇区
    inc dh ; 下个盘面
    mov cl, 1 ; 盘面起始扇区为1
NextCylinder:
    cmp dh, NUMBER_OF_HEADS ; 检查是否读完整个柱面
    jb ReadSector ; 继续读取当前柱面的扇区
    inc ch ; 下个柱面
    xor dh, dh ; 回到0号磁头
    cmp ch, 1 ; 暂时先读取一个柱面
    jb ReadSector ; 读取当前柱面的扇区
    call ReadBootloaderOK ; bootloader加载完毕
Boot:
    jmp BOOTLOADER_BASE
Error:
ReadBootloaderError:
    push si
    mov si, READ_BOOTLOADER_ERROR_MSG
    call BIOS_Prompt
    pop si
    ret
READ_BOOTLOADER_ERROR_MSG:
    db "[ERR] Failed to read bootloader from disk.", 0x0d, 0x0a, 0x00

OK:
ReadBootloaderOK:
    push si
    mov si, READ_BOOTLOADER_OK_MSG
    call BIOS_Prompt
    pop si
    ret
READ_BOOTLOADER_OK_MSG:
    db "[OK] Successfully read bootloader from disk.", 0x0d, 0x0a, 0x00
    %include "MBR.S"
%include "BIOS-Utility/BIOS_Prompt.asm"
times (SECTOR_SIZE - ($ - $$) - 2)  db 0   ; ($ - $$)表示当前段已经写入的字节数，末尾两个字节固定
db 0x55, 0xaa
