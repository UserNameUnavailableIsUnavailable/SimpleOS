%ifndef MBR_S
%define MBR_S
; bootloader 在磁盘中的起始扇区
%define  BOOTLOADER_BEGIN_SECTOR (0x02) 
; 读磁盘操作允许重试5次
%define MAX_IO_FAILURE_TIMES (0x05) 
%endif