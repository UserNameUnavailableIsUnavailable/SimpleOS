#include <IO/VideoTextMode.h>
#include <Memory/PageScheme.h>

/* 
@brief 复制一行到指定位置
@param dwDstLine 目标行
@param dwSrcLine 被复制的行
@return void
*/
inline void __cdecl VideoTextModeCopyLine(DWORD dwDstLine, DWORD dwSrcLine)
{
    dwDstLine *= 160; // 每行 160 字节，乘以 160 得到该行首字符相对于基址偏移量
    dwSrcLine *= 160; // 每行 160 字节，乘以 160 得到该行首字符相对于基址偏移量
    for (int _ = 0; _ < 160; _ += 2)
    {
        *((LPWORD)(KERNEL_VIDEO_TEXT_MODE_BASE + dwDstLine + _)) = *((LPWORD)(KERNEL_VIDEO_TEXT_MODE_BASE + dwSrcLine + _)); // 每次最多传送一个字（显存限制）
    }
}