%ifndef SCREEN_TEXTMODE_PUTCHARWITHATTR_ASM
%define SCREEN_TEXTMODE_PUTCHARWITHATTR_ASM
; PutCharWithAttr(int nChar)
; @param nChar 需要打印的字符（低位表示字符，高位表示属性）
global putchar_with_attr
%include "Kernel/Memory/Segment.S"
%define nChar dword [ebp + 40]
%define nRet dword [ebp + 32]
; short 类型，压栈时对齐到四字节
%define nCursor dword [ebp - 4]
putchar_with_attr:
PutCharWithAttr:
    pusha
    push gs
    mov ax, SEGMENT_VTEXT
    mov gs, ax ; gs 存放显卡文字模式选择子
    mov ebp, esp
    mov edx, nChar ; dx = nChar dl 存放字符，dh 存放属性
    ; int nCursor = LocateCursor()
    call LocateCursor ; eax = LocateCursor()，低 16 位为实际数据
    ; nCursor 存放于栈顶，用于打印字符后调用 PositionCursor 调整显卡光标寄存器
    ; ebx 存放光标对应的显存偏移地址    
    push dword 0 ; int nCursor = 0;
    mov nCursor, eax ; nCursor = eax
    mov ebx, eax ; ebx = eax
    shl ebx, 1 ; ebx *= 2 （每个字符占用 2 字节，ebx 乘以 2 得到光标对应的显存段内偏移）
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
    jb PutCharWithAttr.Done
    jmp PutCharWithAttr.Put
PutCharWithAttr.Bell:
; 暂时什么也不做
    jmp PutCharWithAttr.Done
PutCharWithAttr.Backspace:
    sub ebx, 2 ; 上一个字符位置（每个字符 2 字节）
    dec nCursor ; 光标指向上一个字符
    mov dl, 0x20 ; 空格字符占位
    mov dh, 0b0000_0000 ; 黑色背景，黑色字符
    mov [gs:ebx], dx
    mov nRet, 0x08 ; nRet = '\b'
    jmp PutCharWithAttr.Done
PutCharWithAttr.HorizontalTab:
    shr eax, 3 ; eax /= 8
    inc eax ; eax++
    shl eax, 3 ; eax *= 8
    mov nCursor, eax ; nCursor = ax
    mov nRet, 0x09 ; nRet = '\t'
    jmp PutCharWithAttr.Done
PutCharWithAttr.LineFeed:
    add nCursor, 80
    mov nRet, 0x0A ; nRet = '\n'
    jmp PutCharWithAttr.Done
PutCharWithAttr.VerticalTab:
    add nCursor, 80 ; 移动到当前列的下一行
    mov nRet, 0x0B ; nRet = '\v'
    jmp PutCharWithAttr.Done
PutCharWithAttr.CarriageReturn:
    mov cl, 80 ; cl = 80
    call div16 ; cl = ax % 80 ax /= 80
    mov cx, 80
    mul cx ; ax *= 80（0 <= ax <= 0xFFF0）
    mov nCursor, eax ; nCursor = eax
    mov nRet, 0x0D ; nRet = '\r'
    jmp PutCharWithAttr.Done
PutCharWithAttr.Put:
    mov [gs:ebx], dx
    inc nCursor ; 移动光标到下个位置
    movzx nRet, dx
PutCharWithAttr.Done:
    call PositionCursor ; 修改指针位置，此时栈顶存放的临时参数即为 nCursor
    add esp, 4
    pop gs
    popa
    ret
%undef nChar
%undef nCursor
%include "Screen/TextMode/LocateCursor.asm"
%include "Screen/TextMode/PositionCursor.asm"
%include "Util/div16.asm"
%endif