%ifndef REAL_MODE_MEMORY_LAYOUT_S
%define REAL_MODE_MEMORY_LAYOUT_S
; MBR 装载位置
%define MBR_BASE (0x7c00) 
; MBR 占用512字节
%define MBR_SIZE (0x200) 
; bootloader 装载位置
%define BOOTLOADER_BASE (0x800) 
; bootloader 占用2048字节
%define BOOTLOADER_SIZE (0x800) 
%endif