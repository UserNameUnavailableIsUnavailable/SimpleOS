#include "SimpleDef.h"
#include "IO/screen.h"
#include "IO/port.h"
#include "Memory/Segment.h"


WORD __cdecl VTextLocateCursor(void)
{
    /*
    * 向地址寄存器传入选项，再从数据寄存器取出数据
    * 先取出光标高字节，再取出光标低字节
    */
    outb(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_CURSOR_LOCATION_HIGH);
    BYTE bCursorPosHigh = inb(CRT_CONTROLLER_DATA_REG);
    outb(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_CURSOR_LOCATION_LOW);
    BYTE bCursorPosLow = inb(CRT_CONTROLLER_DATA_REG);
    return MAKEWORD(bCursorPosLow, bCursorPosHigh);
}

void __cdecl VTextPositionCursor(WORD wPosition)
{
    wPosition = wPosition % (VTEXT_LIMIT >> 2); // 光标限制在 VTEXT 段内，多出部分 wrap around
    /*
    * 向地址寄存器传入选项，再向数据寄存器取出数据 
    */
    outb(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_CURSOR_LOCATION_HIGH);
    outb(CRT_CONTROLLER_DATA_REG, (BYTE)(wPosition >> 8)); // 写入高位
    outb(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_CURSOR_LOCATION_LOW);
    outb(CRT_CONTROLLER_DATA_REG, (BYTE)(wPosition)); // 写入低位
}

void __cdecl VTextClear(void)
{
   VTextPositionCursor(0);
   __asm__(
        "pushl %%eax\n"
        "pushl %%esi\n"
        "pushl %%gs\n"
        "movw %[macro_SEGMENT_VTEXT], %%ax\n"
        "movw %%ax, %%gs\n"
        "movl $0, %%esi\n"
        ".loop:\n"
            "cmpl %[macro_VTEXT_LIMIT], %%esi\n"
            "ja .done\n"
            "movw $0, %%gs:(%%esi)\n"
            "add $2, %%esi\n"
            "jmp .loop\n"
        ".done:\n"
        "popl %%gs\n"
        "popl %%esi\n"
        "popl %%eax\n"
    : 
    : [macro_SEGMENT_VTEXT] "n" (SEGMENT_VTEXT), 
      [macro_VTEXT_LIMIT] "n" (VTEXT_LIMIT)
   );
}

int __cdecl VTextPutCharWithAttr(int nChar)
{
    __asm__(
        "pushl %%eax\n"
        "movw %[macro_SEGMENT_VTEXT], %%ax\n"
        "movw %%ax, %%gs\n"
        "popl %%eax\n"
        :
        : [macro_SEGMENT_VTEXT] "n" (SEGMENT_VTEXT)
    ); // gs 指向 VTEXT 段
    WORD wCursor = VTextLocateCursor(); // 光标位置
    DWORD dwVTextOff = wCursor << 1; // dwVTextOff = dwCursor * 2
    if ((nChar & 0xFF) >= 20)
    {
        __asm__(
            "movw %[nChar], %%gs:(%[dwVTextOff])\n" 
            :
            : [nChar] "nr" ((WORD)nChar), [dwVTextOff] "r" (dwVTextOff)
        ); // 在光标处写入字符
        wCursor++; // 光标后移
        VTextPositionCursor(wCursor); // 设定光标新位置
    }
    else if ((nChar & 0xFF) == 0)
    {

    }
    else if ((nChar & 0xFF) == '\b')
    {
        wCursor--; // 光标前移
        dwVTextOff -= 2;
        VTextPositionCursor(wCursor); // 设定光标新位置
        __asm__(
            "movw %[whitespace], %%gs:(%[dwVTextOff])\n"
            :
            : [whitespace] "r" ((WORD)(0xFF00 & nChar | ' ')), [dwVTextOff] "r" (dwVTextOff) /* 保留颜色，但字符替换为空格 */
        ); // 光标新位置填充为空格
    }
    else if ((nChar & 0xFF) == '\t')
    {
        wCursor <<= 3; // nCursor /= 8，当前处于第几个制表位
        wCursor++; // 下个制表位
        wCursor >>= 3; // nCursor *= 8
        VTextPositionCursor(wCursor);
    }
    else if ((nChar & 0xFF) == '\n')
    {
        wCursor += 80; // 下一行
        VTextPositionCursor(wCursor);
    }
    else if ((nChar & 0xFF) == '\v')
    {
        wCursor += 80; // 下一行
        VTextPositionCursor(wCursor);
    }
    else if ((nChar & 0xFF) == '\r')
    {
        wCursor /= 80; // 当前处于第几行
        wCursor *= 80; // 行首
        VTextPositionCursor(wCursor);
    }
    else // 不可打印字符
    {
        VTextPutCharWithAttr((nChar & 0xFF00) | (int)'?'); // 保留颜色，输出问号
    }
    return nChar;
}

int __cdecl VTextPutString(PCSTR pcstr, int nColor)
{
    PCSTR pBegin = pcstr;
    while (*pcstr != 0)
    {
        VTextPutCharWithAttr((int)*pcstr & 0x00FF | (nColor << 8)); // 颜色部分清零后设定为指定颜色
        pcstr++;
    }
    return pcstr - pBegin;
}
