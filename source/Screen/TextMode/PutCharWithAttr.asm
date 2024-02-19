%ifndef SCREEN_TEXTMODE_PUTCHARWITHATTR_ASM
%define SCREEN_TEXTMODE_PUTCHARWITHATTR_ASM
; PutCharWithAttr(WORD wChar)
; @param wChar 需要打印的字符（低位表示字符，高位表示属性）
global PutCharWithAttr
%include "Memory/Segment.S"
%define wChar word [ebp + 40]
; short 类型，压栈时对齐到四字节
%define wCursor word [ebp - 4]
PutCharWithAttr:
    pusha
    push gs
    mov ax, SEGMENT_VTEXT
    mov gs, ax ; gs 存放显卡文字模式选择子
    mov ebp, esp
    mov dx, wChar ; dx = wChar dl 存放字符，dh 存放属性
    ; short wCursor = LocateCursor()
    call LocateCursor ; ax = LocateCursor()
    ; wCursor 存放于栈顶，用于打印字符后调用 PositionCursor 调整显卡光标寄存器
    ; bx 存放光标对应的显存偏移地址    
    push dword 0 ; short wCursor = 0;
    mov wCursor, ax ; cursor = ax
    mov bx, ax ; bx = ax
    shl bx, 1 ; bx *= 2 （每个字符占用 2 字节，bx 乘以 2 得到光标对应的显存段内偏移）
PutCharWithAttr.IsNull: ; 0x00
    cmp dl, 0
    je PutCharWithAttr.Done
PutCharWithAttr.IsBell: ; 0x07
    cmp dl, 0x07
    je PutCharWithAttr.Bell
PutCharWithAttr.IsBackspace: ; 0x08
    cmp dl, 0x08
    je PutCharWithAttr.Backspace
PutCharWithAttr.IsHorizontalTab: ; 0x09
    cmp dl, 0x09
    je PutCharWithAttr.HorizontalTab
PutCharWithAttr.IsLineFeed: ; 0x0A
    cmp dl, 0x0A
    je PutCharWithAttr.LineFeed
PutCharWithAttr.IsVerticalTab: ; 0x0B
    cmp dl, 0x0B
    je PutCharWithAttr.VerticalTab
PutCharWithAttr.IsCarriageReturn: ; 0x0D
    cmp dl, 0x0D
    je PutCharWithAttr.CarriageReturn
PutCharWithAttr.IsGreaterThan0x1F: ; 0x00 ~ 0x20 为控制字符
    cmp dl, 0x20
    jbe PutCharWithAttr.Done
    jmp PutCharWithAttr.Put
PutCharWithAttr.Bell:
; 暂时什么也不做
    jmp PutCharWithAttr.Done
PutCharWithAttr.Backspace:
    sub bx, 2 ; 上一个字符位置（每个字符 2 字节）
    dec wCursor ; 光标指向上一个字符
    mov dl, 0x20 ; 空格字符占位
    mov dh, 0b0000_0000 ; 黑色背景，黑色字符
    mov [gs:bx], dx
    jmp PutCharWithAttr.Done
PutCharWithAttr.HorizontalTab:
    shr ax, 3 ; ax /= 8
    inc ax ; ax++
    shl ax, 3 ; ax *= 8
    mov wCursor, ax ; wCursor = ax
    jmp PutCharWithAttr.Done
PutCharWithAttr.LineFeed:
PutCharWithAttr.VerticalTab:
    add wCursor, 80 ; 移动到当前列的下一行
    jmp PutCharWithAttr.Done
PutCharWithAttr.CarriageReturn:
    mov cl, 80 ; cl = 80
    call div16 ; cl = ax % 80 ax = ax / 80
    mov cx, 80
    mul cx ; ax *= 80（0 <= ax <= 0xFFF0）
    mov wCursor, ax ; wCursor = ax
    jmp PutCharWithAttr.Done
PutCharWithAttr.Put:
    mov [gs:bx], dx
    inc wCursor ; 移动光标到下个位置
PutCharWithAttr.Done:
    call PositionCursor ; 修改指针位置，此时栈顶存放的临时参数即为 wCursor
    add esp, 4
    pop gs
    popa
    ret
%undef wChar
%undef wCursor
%include "Screen/TextMode/LocateCursor.asm"
%include "Screen/TextMode/PositionCursor.asm"
%include "Util/div16.asm"
%endif