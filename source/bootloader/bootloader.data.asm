%ifndef BOOTLOADER_DATA_ASM
%define BOOTLOADER_DATA_ASM
%include "bootloader.S"
%include "RealModeMemoryLayout.S"
section bootloader.data vstart=(BOOTLOADER_BASE + BOOTLOADER_DATA_OFFSET)

; ARDST
times ARDST_SIZE db 0
;ARDS Count
ARDS_count dd 0
; GDT
GDT_VOID: dq 0 ; 空 GDT 表项，第一个 GDT 表项无效
GDT_CODE: dq CODE_SEGMENT_DESCRIPTOR
GDT_DATA: dq DATA_SEGMENT_DESCRIPTOR
GDT_GRAPHIC_TEXT_MODE: dq GRAPHIC_TEXT_MODE_DATA_SEGMENT_DESCRIPTOR
times (GDT_SIZE - ($ - GDT_VOID)) db 0; 预留 GDT 表项空间，共计128个 GDT 表项

;; 本段内容加载到 GDTR ，注意小端字节序
lpGDT dw GDT_LIMIT ; GDT 占用空间
    dd BOOTLOADER_GDT_BASE ; GDT 基址

times (BOOTLOADER_DATA_SIZE - ($ - $$)) db 0
%endif