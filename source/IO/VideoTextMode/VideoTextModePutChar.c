#include <IO/VideoTextMode.h>

/*
@brief 打印字符
@param nChar 字符
@param nColor 字符颜色
@return 打印的带属性字符
*/
int __cdecl VideoTextModePutChar(int nChar, int nColor)
{
    nChar = nChar & 0x00FF | ((nColor & 0x00FF) << 8);
    VideoTextModePutCharWithAttr(nChar);
    return nChar;
}