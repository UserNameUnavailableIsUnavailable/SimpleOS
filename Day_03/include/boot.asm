MBR_BASE             equ       0x7c00
BOOTLOADER_BASE      equ       0x8000
DISK_HEADS_COUNT     equ       2
DISK_SECTORS_COUNT   equ       18
MAX_IO_FAILURE_TIMES equ       9
DISK_SECTOR_SIZE     equ       0x200 ; 一个扇区大小为512B
BEGIN_CYLINDER       equ       0
END_CYLINDER         equ       9