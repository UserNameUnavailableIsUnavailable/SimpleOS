#include <IO/VideoTextMode.h>
#include <Memory/PageScheme.h>

/* 
@brief 从 wStart 开始，向后清空 nLines 行
@param dwStart 起始行号
@param dwcLines 需要清空的行数
@return void
*/
inline void __cdecl VideoTextModeClearLine(DWORD dwStart, DWORD dwcLines)
{
    dwStart *= 160; // 每行 160 字节，乘以 160 得到行首字符相对于基址的偏移量
    DWORD dwEnd = dwStart + dwcLines * 160; // 结束位置的后一个字符
    while (dwStart < dwEnd)
    {
        *((LPWORD)(KERNEL_VIDEO_TEXT_MODE_BASE + dwStart)) = 0;
        dwStart += 2;
    }
}
