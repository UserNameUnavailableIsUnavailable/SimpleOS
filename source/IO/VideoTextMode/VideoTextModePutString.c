#include <IO/VideoTextMode.h>

/*
@brief 打印字符串
@lpcstr 字符串
@return 字符个数（包含 '\0'）
*/
int VideoTextModePutString(LPCSTR lpcstr)
{
    LPCSTR lpcsBegin = lpcstr;
    while (*lpcstr != 0)
    {
        VideoTextModePutChar(*lpcstr); /* 颜色部分清零后设定为指定颜色 */
        lpcstr++;
    }
    return lpcstr - lpcsBegin;
}