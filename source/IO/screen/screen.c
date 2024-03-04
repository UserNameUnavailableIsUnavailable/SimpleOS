#include "SimpleDef.h"
#include "IO/screen.h"
#include "Util/intrin.h"
#include "Memory/Segment.h"
#include "Util/stdlib.h"

static WORD __cdecl VTextLocateCursor(void);
static WORD __cdecl VTextLocateStart(void);
static void __cdecl VTextPositionCursor(WORD wPosition);
static void __cdecl VTextPositionStart(WORD wPosition);

static inline void __cdecl VTextCopyLine(DWORD dwDstLine, DWORD dwSrcLine);
static inline void __cdecl VTextClearLine(DWORD dwStart, DWORD dwLines);

static int __cdecl VTextPutCharWithAttr(int nChar);

static WORD __cdecl VTextLocateCursor(void)
{
    /*
    * 向地址寄存器传入选项，再从数据寄存器取出数据
    * 先取出光标高字节，再取出光标低字节
    */
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_CURSOR_LOCATION_HIGH);
    BYTE bCursorPosHigh = __inbyte(CRT_CONTROLLER_DATA_REG);
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_CURSOR_LOCATION_LOW);
    BYTE bCursorPosLow = __inbyte(CRT_CONTROLLER_DATA_REG);
    return MAKEWORD(bCursorPosLow, bCursorPosHigh);
}

/* 读取当前屏幕对应内存起始位置 */
static WORD __cdecl VTextLocateStart(void)
{
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_START_ADDR_HIGH);
    BYTE bStartHigh = __inbyte(CRT_CONTROLLER_DATA_REG);
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_START_ADDR_LOW);
    BYTE bStartLow = __inbyte(CRT_CONTROLLER_DATA_REG);
    return MAKEWORD(bStartLow, bStartHigh);
}

static void __cdecl VTextPositionStart(WORD wPosition)
{
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_START_ADDR_HIGH);
    __outbyte(CRT_CONTROLLER_DATA_REG, wPosition >> 8);
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_START_ADDR_LOW);
    __outbyte(CRT_CONTROLLER_DATA_REG, wPosition);
}

/* 上卷若干行 */
// void __cdecl VTextScroll(WORD nLines)
// {
//     WORD wStart = VTextLocateStart(); // 显示区域内存起始地址
//     WORD wLine = wStart % 160; // 当前处于第几行
//     wLine += nLines; // 上卷后的行号
//     if (wLine > 7 * 25) // 处于最后一页，需要将当前页整个向上平移
//     {
//         for (int i = 0; i < 25; i++) // 每页 25 行
//         {
//             VTextCopyLine(i, wLine + i); // 将当前页面范围全部抄到起始页面
//         }
//         wLine = 0; // 从第零行开始
//     }
//     wStart += wLine * 160; // 每行 160 字节
//     VTextPositionStart(wStart);
// }

/* 
复制一行到指定位置
@param dwDstLine
@param dwSrcLine
@return void
@note 使用该函数前，须自行将 GS 寄存器设置为 VTEXT 段选择子，提高执行效率（尤其是在循环中）
*/
static inline void __cdecl VTextCopyLine(DWORD dwDstLine, DWORD dwSrcLine)
{
    dwDstLine *= 160;
    dwSrcLine *= 160;
    /* 认为 GS 已经指向正确的段 */
    __asm
    {
            push ecx
            push esi
            push edi
            mov ecx, 80
            mov edi, dwDstLine
            mov esi, dwSrcLine
        VTextCopyLine_Loop:
            mov ax, gs:[esi]
            mov gs:[edi], ax
            add edi, 2
            add esi, 2
            loop VTextCopyLine_Loop

            pop edi
            pop esi
            pop ecx
    }
    // __asm__(
    //     "movw %%gs, %[w_GS]\n"
    //     "movw %[macro_SEGMENT_VTEXT], %%gs\n"
    //     : [w_GS] "=R" (w_GS)
    //     : [macro_SEGMENT_VTEXT] "R" (SEGMENT_VTEXT)
    // );

    // __asm__(
    //     "push %%ecx\n"
    //     "push %%eax\n"
    //     "push %%esi\n"
    //     "push %%edi\n"
    //     "movl $80, %%ecx\n"
    //     "mov %[dwDst], %%edi\n"
    //     "mov %[dwSrc], %%esi\n"
    //     "VTextCopyLine.loop:\n"
    //         "movw %%gs:(%%esi), %%ax\n"
    //         "movw %%ax, %%gs:(%%edi)\n"
    //         "addl $2, %%edi\n"
    //         "addl $2, %%esi\n"
    //         "loop VTextCopyLine.loop\n"
    //     "pop %%edi\n"
    //     "pop %%esi\n"
    //     "pop %%eax\n"
    //     "pop %%ecx\n"
    //     :
    //     : [dwSrc] "m" (dwSrcLine),
    //       [dwDst] "m" (dwDstLine)
    // );

    // __asm__(
    //     "movw %[w_GS], %%gs\n"
    //     :
    //     : [w_GS] "R" (w_GS)
    // );
}

/* 
@brief 从 wStart 开始，向后清空 nLines 行
@param dwStart 起始行号
@param dwLines 需要清空的行数
@return void
@note 需要提前设置 GS 寄存器，使其指向正确的段
*/
static inline void __cdecl VTextClearLine(DWORD dwStart, DWORD dwLines)
{
    dwStart *= 160; // 行起始位置对应的段内偏移
    DWORD dwEnd = dwStart + dwLines * 160 - 1; // 结束位置
    __asm
    {
            push edi
            mov edi, dwStart         
        VTextClearLine_Loop:
            cmp edi, dwEnd
            ja VTextClearLine_Done
            mov word ptr gs:[edi],  0
            add edi, 2
            jmp VTextClearLine_Loop
        VTextClearLine_Done:
            pop edi
    }
//     __asm__(
//         "push %%gs\n"
//         "movw %[macro_SEGMENT_VTEXT], %%gs\n"
//         "VTextClearLine.loop:\n"
//             "cmpl %[dwEnd], %[dwStart]\n"
//             "ja VTextClearLine.done\n"
//             "movw $0, %%gs:(%[dwStart])\n"
//             "add $2, %[dwStart]\n"
//             "jmp VTextClearLine.loop\n"
//         "VTextClearLine.done:"
//             "pop %%gs\n"
//     : 
//     : [macro_SEGMENT_VTEXT] "R" (SEGMENT_VTEXT),
//       [dwStart] "r" ((DWORD)dwStart),
//       [dwEnd] "rm" ((DWORD)dwEnd)
//    );
}

static void __cdecl VTextPositionCursor(WORD wPosition)
{
    // wPosition = wPosition % (VTEXT_LIMIT >> 2); // 光标限制在 VTEXT 段内，多出部分 wrap around
    WORD wStart = VTextLocateStart() / 160; // 页面起始行
    WORD wCursorRow = wPosition / 80; // 光标所在行
    WORD wCursorColumn = wPosition % 80; // 光标所在列
    if (wCursorRow > wStart + 24) // 一页最多容纳 25 行
    {
        // 上卷一行，即：当前页 1 ~ 24 行整体上移，光标仍然保持在 24 行，列数相应改变
        for (int i = wStart + 1; i < wStart + 25; i++)
        {
            VTextCopyLine(i - 1, i);
        }
        wCursorRow = wStart + 24; // 当前页第 24 行
        VTextClearLine(wCursorRow, 1); // 光标所在行清零
        wPosition = wCursorRow * 80 + wCursorColumn; // 光标位置改变
    }
    /*
    * 向地址寄存器传入选项，再向数据寄存器取出数据 
    */
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_CURSOR_LOCATION_HIGH);
    __outbyte(CRT_CONTROLLER_DATA_REG, (BYTE)(wPosition >> 8)); // 写入高位
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_CURSOR_LOCATION_LOW);
    __outbyte(CRT_CONTROLLER_DATA_REG, (BYTE)(wPosition)); // 写入低位
}

/*
@brief 将整个 VTEXT 段清零
@param void
@return void
*/
void __cdecl VTextClear(void)
{
   VTextPositionCursor(0);
   const WORD cwSEGMENT_VTEXT = SEGMENT_VTEXT;
   const DWORD cwVTEXT_LIMIT = VTEXT_LIMIT;
   __asm
   {
            push gs
            push edi
            mov ax, cwSEGMENT_VTEXT
            mov gs, ax
            mov edi, 0
        VTextClear_Loop:
            cmp edi, cwVTEXT_LIMIT
            ja VTextClear_Done
            mov word ptr gs:[edi], 0
            add edi, 2
            jmp VTextClear_Loop
        VTextClear_Done:
            pop edi
            pop gs
   }
//    __asm__(
//         "pushl %%eax\n"
//         "pushl %%esi\n"
//         "pushl %%gs\n"
//         "movw %[macro_SEGMENT_VTEXT], %%ax\n"
//         "movw %%ax, %%gs\n"
//         "movl $0, %%esi\n"
//         "VTextClear.loop:\n"
//             "cmpl %[macro_VTEXT_LIMIT], %%esi\n"
//             "ja VTextClear.done\n"
//             "movw $0, %%gs:(%%esi)\n"
//             "add $2, %%esi\n"
//             "jmp VTextClear.loop\n"
//         "VTextClear.done:\n"
//         "popl %%gs\n"
//         "popl %%esi\n"
//         "popl %%eax\n"
//     : 
//     : [macro_SEGMENT_VTEXT] "n" (SEGMENT_VTEXT), 
//       [macro_VTEXT_LIMIT] "n" (VTEXT_LIMIT)
//    );
}
/*
@brief 打印自带颜色属性的字符
@param nChar 带有颜色属性的字符
@return 打印的字符
@note 使用前需要指定 GS 段寄存器，使其指向 VText 段
*/
static int  __cdecl VTextPutCharWithAttr(int nChar)
{
    WORD wCursor = VTextLocateCursor(); // 光标位置
    DWORD dwVTextOff = wCursor << 1; // dwVTextOff = dwCursor * 2
    if ((nChar & 0xFF) >= 20)
    {
        __asm
        {
            push eax
            push edi
            mov eax, nChar
            mov edi, dwVTextOff
            mov word ptr gs:[edi], ax
            pop edi
            pop eax
        }
        // __asm__
        // (
        //     "movw %[nChar], %%gs:(%[dwVTextOff])\n" 
        //     :
        //     :   [nChar] "nr" ((WORD)nChar), 
        //         [dwVTextOff] "r" (dwVTextOff)
        // ); // 在光标处写入字符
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
        nChar = 0xFF00 & nChar | ' '; // 字符替换为空格，颜色属性保留
        __asm
        {
            push eax
            push edi
            mov eax, nChar
            mov edi, dwVTextOff
            mov word ptr gs:[edi], ax
            pop edi
            pop eax
        }
        // __asm__
        // (
        //     "movw %[whitespace], %%gs:(%[dwVTextOff])\n"
        //     :
        //     : [whitespace] "r" ((WORD)(0xFF00 & nChar | ' ')), [dwVTextOff] "r" (dwVTextOff) /* 保留颜色，但字符替换为空格 */
        // ); // 光标新位置填充为空格
    }
    else if ((nChar & 0xFF) == '\t')
    {
        wCursor >>= 3; // nCursor /= 8，当前处于第几个制表位
        wCursor++; // 下个制表位
        wCursor <<= 3; // nCursor *= 8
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
    // __asm__
    // (
    //     "movw %[w_GS], %%gs"
    //     :
    //     : [w_GS] "R" (w_GS)
    // ); // 恢复 GS 为原值
    return nChar;
}


/*
@brief 打印字符串
@lpcstr 字符串
@nColor 字符颜色
@return 字符个数（包含 '\0'）
*/
int __cdecl VTextPutString(LPCSTR lpcstr, int nColor)
{
    LPCSTR lpcsBegin = lpcstr;
    volatile WORD wGS = 0;
    const WORD cwSEGMENT_VTEXT = SEGMENT_VTEXT;
    __asm
    {
        mov ax, gs
        mov wGS, ax
        mov ax, cwSEGMENT_VTEXT
        mov gs, ax
    }
    while (*lpcstr != 0)
    {
        VTextPutCharWithAttr((int)*lpcstr & 0x00FF | (nColor << 8)); // 颜色部分清零后设定为指定颜色
        lpcstr++;
    }
    __asm
    {
        mov ax, wGS
        mov gs, ax
    }
    return lpcstr - lpcsBegin;
}

/*
@brief 打印字符
@param nChar 字符
@param nColor 字符颜色
@return 打印的带属性字符
*/
int __cdecl VTextPutChar(int nChar, int nColor)
{
    nChar = nChar & 0x00FF | ((nColor & 0x00FF) << 8);
    const WORD cwSEGMENT_VTEXT = SEGMENT_VTEXT;
    volatile WORD wGS;
    __asm
    {
        mov ax, gs
        mov wGS, ax
        mov ax, cwSEGMENT_VTEXT
        mov gs, ax
    }
    VTextPutCharWithAttr(nChar);
    __asm
    {
        mov ax, wGS
        mov gs, ax
    }
    return nChar;
}

int __cdecl VTextPrintFormatted(LPCSTR lpcsFmt, int nColor, ...)
{
    int ret = 0;
    LPINT lpParamBase = &nColor + 1; // 首个参数地址
    DWORD dwIndex = 0u; // 第几个参数
    BOOL bParseFlag = FALSE;
    while (*lpcsFmt)
    {
        if (!bParseFlag) // 当前字符不解析
        {
            if (*lpcsFmt == '%') // 下个字符解析
            {
                bParseFlag = TRUE; // 下个字符解析
            }
            else // 正常字符
            {
                VTextPutChar((int)*lpcsFmt, nColor); // 打印字符
                ret++;
            }
            lpcsFmt++; // 下个字符
        }
        else // 当前字符解析
        {            
            bParseFlag = FALSE; // 下个字符不解析 
            if (*lpcsFmt == 'd') // 整数
            {
                char buf[33];
                ret += VTextPutString(itoa(*(int*)(lpParamBase + dwIndex), buf, 10), nColor) - 1;
                dwIndex++;
            }
            else if (*lpcsFmt == 'u') // 无符号整数
            {
                char buf[33];
                ret += VTextPutString(utoa(*(unsigned int*)(lpParamBase + dwIndex), buf, 10), nColor) - 1;
                dwIndex++;
            }
            else if (*lpcsFmt == 'x') // 十六进制
            {
                char buf[9];
                ret += VTextPutString(itoa(*(int*)(lpParamBase + dwIndex), buf, 16), nColor) - 1;
                dwIndex++;
            }
            else if (*lpcsFmt == 'c') // 字符，传参时字符提升为 4 字节
            {
                VTextPutChar(*(int*)(lpParamBase + dwIndex), nColor);
                ret++;  // 一个字符
                dwIndex++;
            }
            else if (*lpcsFmt == 's') // 字符串
            {
                LPCSTR lpcs = (LPCSTR)*(lpParamBase + dwIndex); // 指向字符串的指针
                ret += VTextPutString(lpcs, nColor) - 1;
                dwIndex++;
            }
            else if (*lpcsFmt == '%') // 转义
            {
                VTextPutChar('%', nColor);
                ret++;
            }
            lpcsFmt++;
        }
    }
    return ret;
}

