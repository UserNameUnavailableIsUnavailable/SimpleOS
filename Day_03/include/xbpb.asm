;; FAT12/16卷扩展BPB结构
db 0x80             ; BPB_DrvNum，0x13中断驱动号，只能是0x80或0x00
db 0x00             ; BS_Reserved1，保留
db 0x29             ; BS_BootSig
dd 0x12270143       ; BS_VolID 卷的序列号，将当前日期和时间拼接得到（仅作标识用）
db "Simple-OS  "    ; BS_VolLab 卷标，必须占11字节
db "FAT12   "       ; BS_FilSysType 文件系统类型，必须填满8字节
times 18 db 0