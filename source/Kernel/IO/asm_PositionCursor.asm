%ifndef _asm_PositionCursor_
%define _asm_PositionCursor_
; void __cdecl asm_PositionCursor(DWORD dwPosition)
%define dwPosition dword [ebp + 36]
[global asm_PositionCursor]
asm_PositionCursor:
    pushad
    mov ebp, esp
    mov ebx, dwPosition ; 取出地址，有效数据存放在 bx 中

    mov dx, 0x03d4 ; CRT Controller Address Register
    mov al, 0x0e ; Cursor Location High Register
    out dx, al ; select CRT Controller Address Register -> Cursor Location High Register
    mov dx, 0x03d5 ; CRT Controller Data Register
    mov al, bh ; High Address
    out dx, al ; Write High Cursor Location

    mov dx, 0x03d4 ; CRT Controller Address Register
    mov al, 0x0f ; Cursor Location Low Register
    out dx, al ; select CRT Controller Address Register -> Cursor Location Low Register
    mov dx, 0x03d5 ; CRT Controller Data Register
    mov al, bl ; Low Address
    out dx, al ; Write Low Cursor Location
    
    popad
    ret
%undef dwPosition
%endif