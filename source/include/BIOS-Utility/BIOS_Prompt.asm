%ifndef BIOS_PROMPT_ASM
%define BIOS_PROMPT_ASM
BIOS_Prompt:
    push ax
    push bx
    mov ah, 0x0e ; 显示 ASCII 字符
    mov bl, 0x05 ; 颜色
FetchAndPrintCharacter:
    mov al, [si]
    inc si
    cmp al, 0
    je PromptFinish
    int 0x10 ; 显卡
    jmp FetchAndPrintCharacter
PromptFinish:
    pop bx
    pop ax
    ret
%endif