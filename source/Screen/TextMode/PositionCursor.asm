%ifndef SCREEN_TEXTMODE_POSITIONCURSOR_ASM
%define SCREEN_TEXTMODE_POSITIONCURSOR_ASM
; __cdecl void PositionCursor(short position)

%define position word [ebp + 36]
PositionCursor:
    pushad
    mov ebp, esp
    movzx ebx, position ; 取出地址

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
%undef position
%endif