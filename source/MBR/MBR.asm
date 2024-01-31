; 以下引导程序参考Microsoft FAT Specification设计

%include "MBR_attributes.asm"
%include "bootloader_attributes.asm"
; org MBR_BASE                      ; 用于定位到MBR
section MBR vstart=MBR_BASE
;; FAT文件系统引导扇区（512B）
jmp LOAD_BOOTLOADER                ; 与0x90共同构成BS_jmpBoot字段（JMP即0xeb），跳转到boostrap以进一步启动bootloader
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
LOAD_BOOTLOADER:
RegInit:    
    xor ax, ax                    ; 初始化ax寄存器为0，用于完成对段寄存器的初始化
    mov ss, ax                    ; 初始化ss寄存器为0
    mov sp, MBR_BASE              ; 跳转前位置为MBR_BASE
    mov ds, ax                    ; 数据段段寄存器初始化为0（默认的段寄存器）
;; boot loader位置为0x0'8000
;; 读磁盘所需参数
;; AH = 0x02表示读磁盘操作 AH=0x0d表示复位磁盘操作
;; ES, BX寄存器共同构成一个512字节扇区调入内存的地址，在这里BX始终为0，表示从段的起始字节处写入
;; DL:=驱动器号 DH:=磁头号（盘片）CH:=扇区号 CL:=扇区号
;; EFLAGS.CF标识读盘成功与否，成功：0，失败：1（有进位则读盘失败）
    mov ax, BOOTLOADER_BASE >> 4                     ; boot loader所在的段地址
    mov es, ax                    ; 缓冲区段地址
    mov bx, 0       ; 缓冲区偏移
    mov dl, 0                     ; 驱动器号
    mov dh, 0                     ; 磁头号
    mov ch, BEGIN_CYLINDER        ; 柱面号
    mov cl, 0x02                  ; 扇区号（1号扇区，即引导扇区，已经由BIOS读入，因此从2号扇区开始读取）
    mov si, 0                     ; 失败计数
    ; jmp ReadSector                ; 开始读取扇区
ReadSector:
    mov ah, 0x02                  ; AH:=0x02表示读磁盘操作
    mov al, 0x01                  ; 读入一个扇区
    int 0x13                      ; 磁盘中断，进行读磁盘操作
    jnc ReadNextSector            ; 成功读取一个扇区到内存，读取下一个扇区
;   jmp RetryReadSector           ; 读取扇区失败，再次尝试（由于紧邻跳转代码，此处跳转可省略，下同）
RetryReadSector:    
    inc si                        ; 读取失败，si（记录失败次数增1）
    cmp si, MAX_IO_FAILURE_TIMES  ; 读取失败次数是否超过限制
    ja  OnReadDiskFailure         ; 读取失败次数超过限制，打印错误消息
;   jmp ResetDisk                 ; 重置磁盘
ResetDisk:                        ; 尝试重置磁盘后再次读取
    mov ah, 0x0d                  ; 重置磁盘选项
    int 0x13                      ; 重置磁盘
    jmp ReadSector                ; 再次尝试读取
ReadNextSector:
    xor si, si                    ; 准备读取下一扇区前将失败计数清零
    inc cl                        ; 下一个扇区
;; 段寄存器不能直接修改
    mov ax, es                    ; 暂存段地址
    add ax, DISK_SECTOR_SIZE >> 4      ; 后移一个段的大小
    mov es, ax                    ; 修改段寄存器
    cmp cl, DISK_SECTORS_COUNT    ; 检查是否已经读完盘面上的所有扇区
    jbe ReadSector                ; （≤）还未读完所有个扇区，继续读取
;   jmp ReadNextSurface           ; 读取下一张盘面
ReadNextSurface:
    mov cl, 0x01                  ; 下一张盘面起始扇区
    inc dh                        ; 磁头增1，读取下一张盘面
    cmp dh, DISK_HEADS_COUNT      ; 磁头数量，对应于盘面数量
    jb ReadSector                 ; 继续读取扇区
;   jmp ReadNextCylinder          ; 读取下一个柱面
ReadNextCylinder:
    xor dh, dh                    ; dh清零，磁头重置为0号
    inc ch                        ; 下一个柱面
    cmp ch, END_CYLINDER          ; 检查是否读完所有柱面
    ja OnReadDiskSuccess          ; 没有读完，继续读取扇区
    jmp ReadSector                ; MBR引导扇区读盘工作完成 
prompt:
    mov al, [si]                  ; 取出一个字符
    add si, 1                     ; SI指向下一个字符
    cmp al, 0                     ; 判断是否到达结尾空字符
    je fin                        ; 引导完成
;; 调用显卡显示ASCII字符
    mov ah, 0x0e                  ; 高位AH设为0e，代表显示ASCII字符，低位AL存放待显示ASCII字符
    mov bl, 0x10                  ; 颜色
    int 0x10                      ; BIOS中断，调用显卡
    jmp prompt  
; fin:
    jmp BOOTLOADER_BASE
    ; hlt                           ; 待机，避免CPU空转吃满CPU
    ; jmp fin                       ; 无限循环
OnReadDiskSuccess:
    mov si, BOOTLOADER_LOADED
    jmp prompt
BOOTLOADER_LOADED:
    db 0x0a
    db "[SUCCESS] bootloader loaded.", 0x0d, 0x0a, 0x00
OnReadDiskFailure:
    mov si, BOOTLOADER_NOT_LOADED 
    jmp prompt 
BOOTLOADER_NOT_LOADED:
    db 0x0a
    db "[ERROR] bootloader not loaded.", 0x0d, 0x0a, 0x00
times 512 - ($ - $$) - 2  db 0   ; ($ - $$)表示当前段已经写入的字节数，末尾两个字节固定
db 0x55, 0xaa
