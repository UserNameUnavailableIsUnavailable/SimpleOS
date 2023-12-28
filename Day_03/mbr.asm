; 以下引导程序参考Microsoft FAT Specification设计

%include "./include/boot.asm"
org MBR_BASE       ; 用于定位到启动程序
;; FAT文件系统引导扇区（512B）
BOOT_SECTOR:
    jmp bootstrap       ; 与0x90共同构成BS_jmpBoot字段（JMP即0xeb），跳转到boostrap以进一步启动bootloader
    db 0x90             ; BS_jmpBoot字段      offset=0，3字节，根据微软文档描述，对应于x86的跳转指令JMP，后跟一个8位立即数
    db "SIMPLEOS"       ; BS_OEMName字段      offset=3，8字节，一般记录格式化改卷的操作系统名称（SIMPLEOS）
    dw 512              ; BPB_BytsPerSec字段  offset=11，2字节（WORD），每个扇区（sector）大小，设置为512字节
    db 1                ; BPB_SecPerClus字段  offset=13，1字节，每个簇的大小（单位为扇区），设置为1个扇区
    dw 1                ; BPB_RsvdSecCnt字段  offset=14，1字，保留用于对齐的扇区数量，一般与簇的大小相同
    db 2                ; BPB_NumFATs字段     offset=16，1字节，卷中的文件分区表数量，一般取2
    dw 224              ; BPB_RootEntCnt字段  offset=17，2字节，详见文档
    dw 2880             ; BPB_TotSec16字段    offset=19，2字节，磁盘扇区数目（总扇区数目不超过0x1'0000）
    db 0xf0             ; BPB_Media字段       offset=21，1字节，标识存储介质类型，0xf0标识可拔插介质
    dw 9                ; BPB_FatSz16字段     offset=22，2字节，一张FAT占用的扇区数目
    dw 18               ; BPB_SecPerTrk字段   offset=24，2字节，一条磁道包含的扇区数，用于0x13异常发生时屏蔽坏道
    dw 2                ; BPB_NumHeads字段    offset=26，2字节，磁头数
    dd 0                ; BPB_HiddSec字段     offset=28，4字节，FAT之前的隐藏分区数，由于不使用分区，故置0
    dd 0                ; BPB_TotSec32字段    offset=32，4字节，扇区数，置为0（详见规范）
;; FAT12/16卷扩展BPB结构
    db 0x80             ; BPB_DrvNum，0x13中断驱动号，只能是0x80或0x00
    db 0x00             ; BS_Reserved1，保留
    db 0x29             ; BS_BootSig
    dd 0x12270143       ; BS_VolID 卷的序列号，将当前日期和时间拼接得到（仅作标识用）
    db "Simple-OS  "    ; BS_VolLab 卷标，必须占11字节
    db "FAT12   "       ; BS_FilSysType 文件系统类型，必须填满8字节
    times 18 db 0
bootstrap:
    mov ax, 0 ; 初始化ax寄存器为0
    mov ss, ax ; 初始化ss寄存器为0
    mov sp, MBR_BASE ; 跳转前位置为MBR_BASE
    mov ds, ax ; 数据段段寄存器初始化为0（默认的段寄存器）  
;; boot loader在磁盘中的位置为0x0'8200，低16位表示段内地址（BX），高4位标识段地址（ES）
    mov ax, BOOTLOADER_BASE ; boot loader在磁盘中的位置
;; 读磁盘所需参数
    mov es, ax ; 缓冲区段地址
    mov ah, 0x02 ; int 13h, function 02h
    mov al, 1 ; 读取一个扇区
    mov bx, 0 ; 缓冲区偏移量 软盘读出的数据装载到内存的位置为es << 4 + bx
    mov ch, 0 ; 柱面号
    mov cl, 2 ; 扇区号
    mov dh, 0 ; 磁头号
    mov dl, 0x00 ; 驱动器号
    mov si, 0 ; 读取磁盘的失败次数
;; 读取磁盘
read_disk:
    int 0x13 ; 磁盘中断，进行读磁盘操作
    jnc welcome ; EFLAGS.CF寄存器大小为1位，保存进位信息，这里用来指示读盘操作是否成功（0）
    add si, 1 ; 失败次数增加1
    cmp si, MAX_IO_FAILURE_TIMES ; 比较si和最大允许的失败次数
    jae error
;; 复位磁盘状态
reset_disk:
    mov ah, 0x00
    mov dl, 0x00
    int 0x13 ; reset
;; 再次尝试读取磁盘
retry_read_disk:
    mov ah, 0x0d
    mov dl, 0x00
    jmp read_disk
prompt:
    mov al, [si] ; 取出一个字符
    add si, 1 ; SI指向下一个字符
    cmp al, 0 ; 判断是否到达结尾空字符
    je fin
    ;; 调用显卡显示ASCII字符
    mov ah, 0x0e ; 高位AH设为0e，代表显示ASCII字符，低位AL存放待显示ASCII字符
    mov bl, 0x04 ; 颜色
    int 0x10 ; BIOS中断，调用显卡
    jmp prompt

fin:
    hlt ; 待机，避免CPU空转吃满CPU
    jmp fin ; 无限循环

welcome:
    mov si, welcome_banner
    jmp prompt

error:
    mov si, error_msg
    jmp prompt

welcome_banner:
    db 0x0d, 0x0a ; CRLF换行
    db "[SUCCESS] Welcome to Simple OS!", 0x0d, 0x0a, 0

error_msg:
    db 0x0d, 0x0a
    db "[ERROR] Failed to read disk.", 0x0a, 0

times 512 - ($ - $$) - 2  db 0; ($ - $$)表示当前段已经写入的字节数，末尾两个字节固定

db 0x55, 0xaa