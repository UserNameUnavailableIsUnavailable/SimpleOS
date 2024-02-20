%ifndef SCREEN_TEXTMODE_PUTSTRING
%define SCREEN_TEXTMODE_PUTSTRING
global puts
puts:
; PutString(LPCSTR lpcstr)
%define lpcstr dword [ebp + 40]
%define nRet dword [ebp + 32]
%define nCursor dword [ebp - 4]
PutString:
    pusha
    push gs
    mov ax, SEGMENT_VTEXT
    mov gs, ax
    push dword 0 ; int nCursor = 0
    call Screen.TextMode.LocateCursor ; eax = LocateCursor()
    mov nCursor, eax ; nCursor = eax
    mov ebx, eax ; ebx = eax
    shl ebx, 1 ; ebx *= 2 为显存有效地址
    xor edi, edi ; edi 保存字符长度，将被作为返回值
    mov esi, lpcstr ; esi = lpcstr
    mov edx, [esi] ; edi = *esi
PutString.Loop:
    cmp edx, 0x20
    jge PutString.PutChar

    cmp edx, 0 ; '\0'
    je PutString.Done

    cmp edx, 0x08 ; '\b'
    je PutString.Backspace

    cmp edx, 0x09 ; '\t'
    je PutString.HorizontalTab

    cmp edx, 0x0A ; '\n'
    je PutString.LineFeed

    cmp edx, 0x0B ; '\v'
    je PutString.VerticalTab

    cmp edx, 0x0D ; '\r'
    je PutString.CarriageReturn

    ; 其余情况均视为不可打印字符，用 "?"代替
    mov dl, '?'
    mov dh, 0b0000_1111
PutString.PutChar:
    mov dh, 0b0000_1111
    mov [gs:ebx], dx
PutString.Backspace:

    
PutString.
PutString.Done:
    mov nRet, edi ; 字符长度保存在 eax 中
    popa
    ret
%undef lpcstr
%endif