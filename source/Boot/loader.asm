%include "Boot/boot_property.S"
%include "Boot/Memory/Segmentation.S"
%include "Boot/Memory/PagedSegmentation.S"
%include "Boot/Memory/PageAttributes.S"
org LOADER_CODE_BASE

[bits 16]
xor ax, ax
mov ds, ax
mov ss, ax
mov esp, LOADER_CODE_BASE ; 用 esp 的目的是同时清零 esp 高位
Boot.Loader.DetectMemory:
    push word ARDS_TABLE_SIZE
    push word ARDS_TABLE_BASE
    call Boot.Memory.GetPhysicalMemoryInfo
    add sp, 2 * 2
; 打开20号地址线
Boot.Loader.Enable_Addr20:
    in al, 0x92
    or al, 0b0000_0010
    out 0x92, al
; 初始化 GDT
Boot.Loader.Initialize_GDT:
    mov bx, GDT_BASE ; GDT 基址
    push word GDT_BASE
    push word GDT_SIZE
    call Boot.Memory.ZeroMemory16
    add sp, 2 * 2
    mov dword [bx], 0
    mov dword [bx + 4], 0
    mov dword [bx + 8], CODE_SEGMENT_DESCRIPTOR
    mov dword [bx + 12], CODE_SEGMENT_DESCRIPTOR >> 32
    mov dword [bx + 16], DATA_SEGMENT_DESCRIPTOR
    mov dword [bx + 20], DATA_SEGMENT_DESCRIPTOR >> 32
    mov dword [bx + 24], GRAPHIC_TEXT_MODE_DATA_SEGMENT_DESCRIPTOR
    mov dword [bx + 28], GRAPHIC_TEXT_MODE_DATA_SEGMENT_DESCRIPTOR >> 32
    push dword GDT_BASE ; GDT 基址
    push word GDT_LIMIT ; GDT 界限
    mov bp, sp ; 保护模式下基址寻址只能用 bx 和 bp
    lgdt [bp]
    add sp, 2 * 2
;; cr0 第一位置位
Boot.Loader.EnableProtectionBit:
    mov eax, cr0
    or eax, 0b0000_0001
    mov cr0, eax
Boot.Loader.RefreshPipeline:
    jmp dword SEGMENT_SELECTOR_CODE:Boot.Loader.EnterProtectedMode
[bits 32]
Boot.Loader.EnterProtectedMode:
    mov ax, SEGMENT_SELECTOR_DATA
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov esp, LOADER_STACK_BASE
    push dword 0b0000_1010
    push dword Boot.Loader.EnterProtectedMode.OK_MSG
    push dword 3040
    call Boot.ProtectedModeUtilities.Print
    add esp, 4 * 3
Boot.Loader.PageMemory:
    ; 页目录表、768 号页表清零
    push PAGE_SIZE
    push PAGE_DIRECTORY_BASE
    call Boot.Memory.ZeroMemory32
    add esp, 4 * 1
    push PAGE_TABLE_768_BASE
    call Boot.Memory.ZeroMemory32
    add esp, 4 * 2
    ; 设置页目录第 0 项和第 768 项
    mov eax, PAGE_TABLE_768_BASE ; 物理页框地址
    or eax, PDE_PRESENT | PDE_WRITEABLE | PDE_USER ; PDE 指向页表、可写
    mov [PAGE_DIRECTORY_BASE + 0 * 4], eax
    mov [PAGE_DIRECTORY_BASE + 768 * 4], eax
; 建立 768 号页表
[bits 32]
Boot.Memory.InstallPageTable768:
    mov ebx, PAGE_TABLE_768_BASE
    ; IVT, BIOS Data, bootloader
    mov eax, 0x00
    or eax, PTE_PRESENT | PTE_WRITEABLE | PDE_USER
    mov [PAGE_TABLE_768_BASE + 0 * 4], eax
    ; EDBA
    mov eax, 0x9F_000
    or eax, PTE_PRESENT
    mov [PAGE_TABLE_768_BASE + 1 * 4], eax
    ; 显存 彩色
    push dword 16
    push dword PTE_PRESENT | PTE_WRITEABLE
    push dword 0xA0_000
    push dword PAGE_TABLE_768_BASE + 2 * 4
    call Boot.Memory.InstallContiguousPTEs
    add esp, 4 * 4
    ; 显存 黑白
    push dword 8
    push dword PTE_PRESENT | PTE_WRITEABLE
    push dword 0xB0_000
    push dword PAGE_TABLE_768_BASE + 18 * 4
    call Boot.Memory.InstallContiguousPTEs
    add esp, 4 * 4
    ; 显存 文本
    push dword 8
    push dword PTE_PRESENT | PTE_WRITEABLE
    push dword 0xB8_000
    push dword PAGE_TABLE_768_BASE + 26 * 4
    call Boot.Memory.InstallContiguousPTEs
    add esp, 4 * 4
    ; 显示适配器 BIOS
    push dword 8
    push dword PTE_PRESENT
    push dword 0xC0_000
    push dword PAGE_TABLE_768_BASE + 34 * 4
    call Boot.Memory.InstallContiguousPTEs
    add esp, 4 * 4
    ; 外围硬件 ROM
    push dword 40
    push dword PTE_PRESENT
    push dword 0xC8_000
    push dword PAGE_TABLE_768_BASE + 42 * 4
    call Boot.Memory.InstallContiguousPTEs
    add esp, 4 * 4
    ; BIOS
    push dword 16
    push dword PTE_PRESENT
    push dword 0xF0_000
    push dword PAGE_TABLE_768_BASE + 82 * 4
    call Boot.Memory.InstallContiguousPTEs
    add esp, 4 * 4
    ; ARDST, GDT
    mov eax, ARDS_TABLE_BASE
    or eax, PTE_PRESENT | PTE_WRITEABLE
    mov [PAGE_TABLE_768_BASE + 98 * 4], eax
    ; 页目录
    mov eax, PAGE_DIRECTORY_BASE
    or eax, PTE_PRESENT | PTE_WRITEABLE
    mov [PAGE_TABLE_768_BASE + 99 * 4], eax
    ; 768 号页表
    mov eax, PAGE_TABLE_768_BASE
    or eax, PTE_PRESENT | PTE_WRITEABLE
    mov [PAGE_TABLE_768_BASE + 100 * 4], eax
    ; 实模式 1 MB 剩余空间
    push dword 155
    push dword PTE_PRESENT | PTE_WRITEABLE
    push dword 0x04
    push dword PAGE_TABLE_768_BASE + 101 * 4
    call Boot.Memory.InstallContiguousPTEs
    add esp, 4 * 4
; 重新加载 GDT
[bits 32]
Boot.Loader.PagingEnable:
    sub esp, 6 ; GDTR 占 6 字节
    sgdt [esp] ; 暂存 GDTR
    mov ebp, esp
    mov ebx, [ebp + 2] ; 取出 GDT 基址
    mov dword [ebx + 8], PAGED_CODE_SEGMENT
    mov dword [ebx + 12], PAGED_CODE_SEGMENT >> 32
    mov dword [ebx + 16], PAGED_DATA_SEGMENT
    mov dword [ebx + 20], PAGED_DATA_SEGMENT >> 32
    mov dword [ebx + 24], PAGED_VIDEO_TEXT_SEGMENT
    mov dword [ebx + 28], PAGED_VIDEO_TEXT_SEGMENT >> 32
    mov dword [ebp + 2], PAGED_GDT_BASE ; GDT 移入内核空间
    lgdt [esp] ; 修改 GDT 基址
    mov eax, PAGE_DIRECTORY_BASE
    mov cr3, eax ; cr3 保存页目录
    mov eax, cr0
    or eax, 0x8000_0000
    mov cr0, eax ; 打开 cr0.pg
    add ebp, 0xC000_0000 ; ebp 指向内核空间
    add esp, 0xC000_0000 ; esp 指向内核空间
    add esp, 6
    push dword 0b0000_1010
    push dword Boot.Loader.Page.OK_MSG
    push dword 3200
    call Boot.ProtectedModeUtilities.Print
    add esp, 4 * 2
    jmp Boot.ProtectedModeUtilities.Halt
Boot.Loader.EnterProtectedMode.OK_MSG:
    db "[OK] Successfully enter into protected mode.", 0x00
Boot.Loader.Page.OK_MSG:
    db "[OK] Successfully page memory.", 0x00
%include "Boot/Memory/GetPhysicalMemoryInfo.asm"
%include "Boot/RealModeUtilities/Halt.asm"
%include "Boot/RealModeUtilities/Print.asm"
%include "Boot/ProtectedModeUtilities/Print.asm"
%include "Boot/ProtectedModeUtilities/Halt.asm"
%include "Boot/Memory/ZeroMemory16.asm"
%include "Boot/Memory/ZeroMemory32.asm"
%include "Boot/Memory/InstallContiguousPTEs.asm"
times (LOADER_CODE_SIZE - ($ - $$)) db 0
