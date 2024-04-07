#include <IO/VideoTextMode.h>
#include <Memory/PageScheme.h>

/*
@brief 打印字符串
@lpcstr 字符串
@nColor 字符颜色
@return 字符个数（包含 '\0'）
*/
int __cdecl VideoTextModePutString(LPCSTR lpcstr, int nColor)
{
    LPCSTR lpcsBegin = lpcstr;
    while (*lpcstr != 0)
    {
        VideoTextModePutCharWithAttr((int)*lpcstr & 0x00FF | (nColor << 8)); // 颜色部分清零后设定为指定颜色
        lpcstr++;
    }
    return lpcstr - lpcsBegin;
}