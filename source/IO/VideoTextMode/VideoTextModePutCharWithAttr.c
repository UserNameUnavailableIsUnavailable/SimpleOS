#include <IO/VideoTextMode.h>
#include <Memory/PageScheme.h>

/*
@brief 打印自带颜色属性的字符
@param nChar 带有颜色属性的字符
@return 打印的字符
*/
int  __cdecl VideoTextModePutCharWithAttr(int nChar)
{
    WORD wCursor = VideoTextModeLocateCursor(); // 光标位置
    DWORD dwVTextModeOff = wCursor << 1; // dwVTextModeOff = dwCursor * 2
    if ((nChar & 0xFF) >= 20)
    {
        *((LPWORD)(KERNEL_VIDEO_TEXT_MODE_BASE + dwVTextModeOff)) = (WORD)nChar;
        wCursor++; // 光标后移
        VideoTextModePositionCursor(wCursor); // 设定光标新位置
    }
    else if ((nChar & 0xFF) == 0)
    {

    }
    else if ((nChar & 0xFF) == '\b')
    {
        wCursor--; // 光标前移
        dwVTextModeOff -= 2;
        VideoTextModePositionCursor(wCursor); // 设定光标新位置
        nChar = 0xFF00 & nChar | ' '; // 字符替换为空格，颜色属性保留
        *((LPWORD)(KERNEL_VIDEO_TEXT_MODE_BASE + dwVTextModeOff)) = (WORD)nChar;
    }
    else if ((nChar & 0xFF) == '\t')
    {
        wCursor >>= 3; // nCursor /= 8，当前处于第几个制表位
        wCursor++; // 下个制表位
        wCursor <<= 3; // nCursor *= 8
        VideoTextModePositionCursor(wCursor);
    }
    else if ((nChar & 0xFF) == '\n')
    {
        wCursor += 80; // 下一行
        VideoTextModePositionCursor(wCursor);
    }
    else if ((nChar & 0xFF) == '\v')
    {
        wCursor += 80; // 下一行
        VideoTextModePositionCursor(wCursor);
    }
    else if ((nChar & 0xFF) == '\r')
    {
        wCursor /= 80; // 当前处于第几行
        wCursor *= 80; // 行首
        VideoTextModePositionCursor(wCursor);
    }
    else // 不可打印字符
    {
        VideoTextModePutCharWithAttr((nChar & 0xFF00) | '?'); // 保留颜色，输出问号
    }
    return nChar;
}
