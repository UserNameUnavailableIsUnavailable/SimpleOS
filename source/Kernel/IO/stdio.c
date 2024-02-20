#include "Kernel/IO/stdio.h"
#include "Kernel/IO/screen.h"

int __cdecl PutChar(int nChar)
{
    DWORD dwCursor = asm_LocateCursor(); // 光标位置
    DWORD dwVtextOff = dwCursor << 1; // dwVtextOff = dwCursor * 2
    if (nChar >= 20)
    {
        asm_PutChar(dwVtextOff, nChar); // 在光标处写入字符
        dwCursor++; // 光标后移
        asm_PositionCursor(dwCursor); // 设定光标新位置
    }
    else if (nChar == 0)
    {

    }
    else if (nChar == '\b')
    {
        dwCursor--; // 光标前移
        dwVtextOff -= 2;
        asm_PositionCursor(dwCursor); // 设定光标新位置
        asm_PutChar(dwVtextOff, ' '); // 光标新位置填充为空格
    }
    else if (nChar == '\t')
    {
        dwCursor <<= 3; // nCursor /= 8，当前处于第几个制表位
        dwCursor++; // 下个制表位
        dwCursor >>= 3; // nCursor *= 8
        asm_PositionCursor(dwCursor);
    }
    else if (nChar == '\n')
    {
        dwCursor += 80; // 下一行
        asm_PositionCursor(dwCursor);
    }
    else if (nChar == '\v')
    {
        dwCursor += 80; // 下一行
        asm_PositionCursor(dwCursor);
    }
    else if (nChar == '\r')
    {
        dwCursor /= 80; // 当前处于第几行
        dwCursor *= 80; // 行首
        asm_PositionCursor(dwCursor);
    }
    else // 不可打印字符
    {

    }
    return nChar;
}

int __cdecl PutString(PCSTR pcstr)
{
    PCSTR begin = pcstr; // 字符串开始处
    while (*pcstr != 0)
    {
        PutChar(*pcstr);
        pcstr++; // 取下个字符
    }
    return pcstr - begin;
}

void ClearHost(void)
{
    asm_ClearHost();
}