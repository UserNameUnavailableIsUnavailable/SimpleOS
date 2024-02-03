%include "bootloader.S"
%include "SegmentDescriptor.S"
%include "Segmentselector.S"
%include "MemoryDetection.S"

SECTION bootloader vstart=BOOTLOADER_BASE

jmp ENTER_PROTECTED_MODE ; 跳过数据定义

; 段描述符
CODE_SEGMENT_DESCRIPTOR equ SEGMENT_DESCRIPTOR_LIMIT | SEGMENT_DESCRITOR_BASE | SEGMENT_DESCRIPTOR_TYPE_CODE | SEGMENT_DESCRIPTOR_TYPE_ACCESSED | SEGMENT_DESCRIPTOR_S_CODEDATA | SEGMENT_DESCRIPTOR_PRESENT | SEGMENT_DESCRIPTOR_DEFAULT32_BIG | SEGMENT_DESCRIPTOR_4KiB_GRANULARITY   
DATA_SEGMENT_DESCRIPTOR equ SEGMENT_DESCRIPTOR_LIMIT | SEGMENT_DESCRITOR_BASE | SEGMENT_DESCRIPTOR_TYPE_WRITE_READ | SEGMENT_DESCRIPTOR_TYPE_ACCESSED | SEGMENT_DESCRIPTOR_S_CODEDATA | SEGMENT_DESCRIPTOR_PRESENT | SEGMENT_DESCRIPTOR_DEFAULT32_BIG | SEGMENT_DESCRIPTOR_4KiB_GRANULARITY
VIDEO_SEGMENT_DESCRIPTOR equ SEGMENT_DESCRIPTOR_LIMIT | SEGMENT_DESCRITOR_BASE | SEGMENT_DESCRIPTOR_TYPE_WRITE_READ
; 段选择子
SEGMENT_SELECTOR_CODE equ (0x1 << 3)
SEGMENT_SELECTOR_DATA equ (0x2 << 3)

; ARDST 表项定义， 200 B
ARDST: times ARDST_SIZE db 0

; GDT 表项定义，
GDT_BASE: dq 0 ; 空 GDT 表项，第一个 GDT 表项无效
GDT_CODE: dq CODE_SEGMENT_DESCRIPTOR
GDT_DATA: dq DATA_SEGMENT_DESCRIPTOR
times 61 dq 0 ; 预留 GDT 表项空间，共计64个 GDT 表项
;; GDT 占用空间（单位：字节）
GDT_SIZE dw ($ - GDT_BASE)
;; GDT 最大偏移地址
GDT_LIMIT dw (GDT_SIZE - 1)
;; 本段内容加载到 GDTR ，注意小端字节序
PTR_GDT dw GDT_LIMIT ; GDT 占用空间
    dd GDT_BASE ; GDT 基址

DETECT_MEMORY:
;; BIOS INT 0x15 SUBROUTINE 0xe820
;; EAX := 0xe820
;; EBX := 0/next_ards
;; ES:DI := buffer
;; ECX := ARDS_SIZE
;; EDX := "SMAP"
INITIALIZE_0X15_0XE820
    mov eax, 0xe820
    xor ebx, ebx
    xor cx, cx
    mov es, cx ; clear ES
    mov di, ARDST_BASE ; base address of ARDS Table
    mov ecx, ARDS_SIZE
    mov edx, "SMAP"
    xor si, si ; counter, from 0 to (ARDST_SIZE / ARDS_SIZE)
GET_MEMORY_INFO:
    int 0x15
    jc GET_MEMORY_INFO_FAILED
    inc si
    cmp si, ARDST_SIZE / ARDS_SIZE ; ARDS Table is full
    je GET_MEMORY_INFO_OK
    cmp ebx, 0 ; All ARDS are returned
    je GET_MEMORY_INFO_OK
    mov eax, 0xe820 ; EAX will be set to "SMAP", so reset EAX to 0xe820 for next int
    add di, ARDS_SIZE ; update di for next iteration
    jmp GET_MEMORY_INFO
GET_MEMORY_INFO_FAILED:
    ; panic mode
GET_MEMORY_INFO_OK:
    ; go on
cmp si, ARDST_SIZE / ARDS_SIZE
jbe GET_MEMORY_INFO
; 进入保护模式
ENTER_PROTECTED_MODE:
ENABLE_20:
;; 打开20号地址线
    in al, 0x92
    or al, 0b0000_0010
    out 0x92, al

;; 加载 GDT
LOAD_GDT:
    lgdt [PTR_GDT]

;; cr0 第一位置位
PROTECTION_ENABLE:
    mov eax, cr0
    or eax, 0b0000_0001
    mov cr0, eax
    jmp dword SEGMENT_SELECTOR_CODE:REFRESH

[bits 32] ; 32 位代码
REFRESH:
    mov ax, SEGMENT_SELECTOR_DATA
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov esp, BOOTLOADER_BASE
    
MESSAGE:
    db "Successfully enter into protected mode.", 0x0d, 0x0a