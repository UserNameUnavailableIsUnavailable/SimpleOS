%ifndef BOOTLOADER_CODE_ASM
%define BOOTLOADER_CODE_ASM
%include "RealModeMemoryLayout.S"
%include "bootloader.S"
section bootloader.code vstart=(BOOTLOADER_BASE + BOOTLOADER_CODE_OFFSET)
jmp DetectMemory
%include "BIOS-Utility/BIOS_Prompt.asm"
%include "CPU_Halt.asm"
%include "Graphics/PrintText.asm"
[bits 16]
DetectMemory:
Initialize_0x15_0xE820:
    mov eax, 0xE820
    xor ebx, ebx
    xor cx, cx
    mov es, cx ; clear ES
    mov di, BOOTLOADER_ARDST_BASE ; base address of ARDS Table
    mov ecx, ARDS_SIZE
    mov edx, "PAMS" ; "SMAP" 小端字节序
    xor si, si ; counter, from 0 to (ARDST_SIZE / ARDS_SIZE)
GetMemoryInfo:
    int 0x15
    jc GetMemoryInfoError
    inc dword [BOOTLOADER_ARDS_COUNT_BASE]
    inc si
    cmp si, ARDST_SIZE / ARDS_SIZE ; ARDS Table is full
    je GetMemoryInfoOK
    cmp ebx, 0 ; All ARDS are returned
    je GetMemoryInfoOK
    mov eax, 0xe820 ; EAX will be set to "SMAP", so reset EAX to 0xe820 for next int
    add di, ARDS_SIZE ; update di for next iteration
    jmp GetMemoryInfo

GetMemoryInfoError:
    mov si, MSG_GET_MEMORY_INFO_ERR
    call BIOS_Prompt
    jmp CPU_Halt
MSG_GET_MEMORY_INFO_ERR:
    db "[ERR] Failed to get memory information.", 0x0d, 0x0a, 0x00
GetMemoryInfoOK:
    mov si, MSG_GET_MEMORY_INFO_OK
    call BIOS_Prompt
    jmp EnterProtectedMode
MSG_GET_MEMORY_INFO_OK:
    db "[OK] Successfully get memory information.", 0x0d, 0x0a, 0x00
; 进入保护模式
EnterProtectedMode:
EnableAddr20:
;; 打开20号地址线
    in al, 0x92
    or al, 0b0000_0010
    out 0x92, al
;; 加载 GDT
LoadGDT:
    lgdt [BOOTLOADER_PTRGDT_BASE]
;; cr0 第一位置位
EnableCR0ProtectionBit:
    mov eax, cr0
    or eax, 0b0000_0001
    mov cr0, eax
RefreshPipeline:
    jmp dword SEGMENT_SELECTOR_CODE:Update
[bits 32] ; 32 位代码
Update:
    mov ax, SEGMENT_SELECTOR_DATA
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov esp, BOOTLOADER_BASE
    dwColor equ 0xA4
    push dword dwColor
    push dword MSG_ENTER_PROTECTED_MODE_OK
    push dword 3040
    call Graphics.PrintText
    add esp, 4 * 3
    ; call BIOS_Prompt
    jmp CPU_Halt
MSG_ENTER_PROTECTED_MODE_OK:
    db "[OK] Successfully enter into protected mode.", 0x00
times (BOOTLOADER_CODE_SIZE - ($ - $$)) db 0
%endif