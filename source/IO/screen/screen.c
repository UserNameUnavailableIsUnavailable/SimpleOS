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
static inline void __cdecl VTextClearLine(DWORD dwStart, DWORD dwcLines);

static int __cdecl VTextPutCharWithAttr(int nChar);

/*
@brief 获取文本模式下的光标位置
@param void
@return 光标位置
*/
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

/*
@brief 读取当前屏幕在显存起始位置
@param void
@return 显存起始位置
*/
static WORD __cdecl VTextLocateStart(void)
{
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_START_ADDR_HIGH);
    BYTE bStartHigh = __inbyte(CRT_CONTROLLER_DATA_REG);
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_START_ADDR_LOW);
    BYTE bStartLow = __inbyte(CRT_CONTROLLER_DATA_REG);
    return MAKEWORD(bStartLow, bStartHigh);
}

/*
@brief 设置屏幕的显存起始地址
@param wPosition 显存地址
@return void
*/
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
@brief 复制一行到指定位置
@param dwDstLine 目标行
@param dwSrcLine 被复制的行
@return void
*/
static inline void __cdecl VTextCopyLine(DWORD dwDstLine, DWORD dwSrcLine)
{
    dwDstLine *= 160; // 每行 160 字节，乘以 160 得到该行首字符相对于基址偏移量
    dwSrcLine *= 160; // 每行 160 字节，乘以 160 得到该行首字符相对于基址偏移量
    for (int _ = 0; _ < 160; _ += 2)
    {
        *((LPWORD)(VTEXT_BASE + dwDstLine + _)) = *((LPWORD)(VTEXT_BASE + dwSrcLine + _)); // 每次最多传送一个字（显存限制）
    }
}

/* 
@brief 从 wStart 开始，向后清空 nLines 行
@param dwStart 起始行号
@param dwcLines 需要清空的行数
@return void
*/
static inline void __cdecl VTextClearLine(DWORD dwStart, DWORD dwcLines)
{
    dwStart *= 160; // 每行 160 字节，乘以 160 得到行首字符相对于基址的偏移量
    DWORD dwEnd = dwStart + dwcLines * 160; // 结束位置的后一个字符
    while (dwStart < dwEnd)
    {
        *((LPWORD)(VTEXT_BASE + dwStart)) = 0;
        dwStart += 2;
    }
}

/*
@brief 设置光标位置
@param wPosition 光标位置
@note 当光标位置超出 80 * 25 页面范围会自动调整
*/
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
@brief 将整个显存文本段清零
@param void
@return void
*/
void __cdecl VTextClear(void)
{
    VTextPositionCursor(0);
    for (int _ = 0; _ < VTEXT_SIZE; _ += 2)
    {
        *((LPWORD)(VTEXT_BASE + _)) = 0;
    }
}
/*
@brief 打印自带颜色属性的字符
@param nChar 带有颜色属性的字符
@return 打印的字符
*/
static int  __cdecl VTextPutCharWithAttr(int nChar)
{
    WORD wCursor = VTextLocateCursor(); // 光标位置
    DWORD dwVTextOff = wCursor << 1; // dwVTextOff = dwCursor * 2
    if ((nChar & 0xFF) >= 20)
    {
        *((LPWORD)(VTEXT_BASE + dwVTextOff)) = (WORD)nChar;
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
        *((LPWORD)(VTEXT_BASE + dwVTextOff)) = (WORD)nChar;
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
        VTextPutCharWithAttr((nChar & 0xFF00) | '?'); // 保留颜色，输出问号
    }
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
    while (*lpcstr != 0)
    {
        VTextPutCharWithAttr((int)*lpcstr & 0x00FF | (nColor << 8)); // 颜色部分清零后设定为指定颜色
        lpcstr++;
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
    VTextPutCharWithAttr(nChar);
    return nChar;
}

/*
@brief 格式化打印
@param lpcsFmt 格式化字符串
@nColor 字符颜色
@... 可变参数
@return 打印的字符数
@note 目前支持 %d %u %x %c %s
*/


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

