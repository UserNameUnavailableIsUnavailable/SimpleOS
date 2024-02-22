#include "IO/stdio.h"
#include "IO/screen.h"

int __cdecl VTextPutChar(int nChar)
{
    DWORD dwCursor = asm_VTextLocateCursor(); // 光标位置
    DWORD dwVtextOff = dwCursor << 1; // dwVtextOff = dwCursor * 2
    if ((nChar & 0xFF) >= 20)
    {
        asm_VTextPutChar(dwVtextOff, nChar); // 在光标处写入字符
        dwCursor++; // 光标后移
        asm_VTextPositionCursor(dwCursor); // 设定光标新位置
    }
    else if ((nChar & 0xFF) == 0)
    {

    }
    else if ((nChar & 0xFF) == '\b')
    {
        dwCursor--; // 光标前移
        dwVtextOff -= 2;
        asm_VTextPositionCursor(dwCursor); // 设定光标新位置
        asm_VTextPutChar(dwVtextOff, ' '); // 光标新位置填充为空格
    }
    else if ((nChar & 0xFF) == '\t')
    {
        dwCursor <<= 3; // nCursor /= 8，当前处于第几个制表位
        dwCursor++; // 下个制表位
        dwCursor >>= 3; // nCursor *= 8
        asm_VTextPositionCursor(dwCursor);
    }
    else if ((nChar & 0xFF) == '\n')
    {
        dwCursor += 80; // 下一行
        asm_VTextPositionCursor(dwCursor);
    }
    else if ((nChar & 0xFF) == '\v')
    {
        dwCursor += 80; // 下一行
        asm_VTextPositionCursor(dwCursor);
    }
    else if ((nChar & 0xFF) == '\r')
    {
        dwCursor /= 80; // 当前处于第几行
        dwCursor *= 80; // 行首
        asm_VTextPositionCursor(dwCursor);
    }
    else // 不可打印字符
    {
        VTextPutChar((nChar & 0xFF00) | (int)'?'); // 保留颜色，输出问号
    }
    return nChar;
}

// int __cdecl VTextPutString(PCSTR pcstr)
// {
//     PCSTR pBegin = pcstr; // 字符串开始处
//     while (*pcstr != 0)
//     {
//         VTextPutChar(*pcstr);
//         pcstr++; // 取下个字符
//     }
//     return pcstr - pBegin;
// }

int __cdecl VTextPutString(PCSTR pcstr, int nColor)
{
    PCSTR pBegin = pcstr;
    while (*pcstr != 0)
    {
        VTextPutChar((int)*pcstr & 0x00FF | (nColor << 8)); // 颜色部分清零后设定为指定颜色
        pcstr++;
    }
    return pcstr - pBegin;
}

void __cdecl VTextClearHost(void)
{
    asm_VTextClearHost();
}