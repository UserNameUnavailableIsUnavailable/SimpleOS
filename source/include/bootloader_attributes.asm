BOOTLOADER_BASE      equ       (0x900) ; bootloader内存装载位置（实模式）
BOOTLOADER_BEGIN_SECTOR equ (0x02) ; bootloader起始扇区

; SEGMENT Descriptor
;; 平坦模型，地址从0开始
SEGMENT_DESCRITOR_BASE equ (0)
;; 段大小限制，平坦模型，32位全1，4 GiB
SEGMENT_DESCRIPTOR_LIMIT equ ((0b1111 << 48) | 0xffff) ; segment limit
;; Type字段，共四位，以下字段分别对应这四位，根据需要设定
SEGMENT_DESCRIPTOR_TYPE_ACCESSED equ (0b1 << 40) ; accessed
SEGMENT_DESCRIPTOR_TYPE_WRITE_READ equ (0b1 << 41) ; writable for data and readable for code (writable indicates readable)
SEGMENT_DESCRIPTOR_TYPE_EXPAND_CONFORM equ (0b1 << 42) ; expand-down for data or conforming for code
SEGMENT_DESCRIPTOR_TYPE_CODE equ (0b1 << 43) ; code (#11 = 1) or data (#11 = 0)
;; code/data（S=1）或 SYSTEM（S=0）段
SEGMENT_DESCRIPTOR_S_CODEDATA equ (0b1 << 44) ; segment for code/data (S set) or system (S clear)
;; 描述符特权级（只使用两种特权级，对应目态和管态）
SEGMENT_DESCRIPTOR_DPL_USER equ (0b11 << 45) ; user mode, kernel mode by default
;; 段是否在内存中
SEGMENT_DESCRIPTOR_PRESENT equ (0b1 << 47) ; present (P set), not present (P clear)
SEGMENT_DEXCRIPTION_AVAILABLE equ (0b1 << 52) ; available bit for OS
SEGMENT_DESCRIPTOR_LONG equ (0b1 << 53) ; 64-bit code (L set), else (L clear)
SEGMENT_DESCRIPTOR_DEFAULT32_BIG equ (0b1 << 54) ; D/B Flag
SEGMENT_DESCRIPTOR_4KiB_GRANULARITY equ (0b1 << 55) ; G Flag (4 KiB Granularity if set)

; Segment selector
;; 请求特权级（Request Privilege Level）
SEGMENT_SELECTOR_RPL_USER equ (0b11) ;; user mode, kernel mode by default
;; 是否 LDT
SEGMENT_SELECTOR_DESCRIPTOR_LDT equ (0b1 << 2)