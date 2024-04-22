#include <SimpleDef.h>
#include <Kernel/GlobalData.h>
#include <Memory/Primitive.h>
/* 
@brief 从 wStart 开始，向后清空 nLines 行
@param dwStart 起始行号
@param dwcLines 需要清空的行数
@return void
*/
void __cdecl VideoTextModeClearLine(DWORD dwStart, DWORD dwcLines)
{
    dwStart *= 80; /* 每行 80 字，乘以 80 得到起始的字 */
    DWORD dwEnd = dwStart + dwcLines * 80; /* 结束位置的后一个字符 */
    while (dwStart < dwEnd)
    {
        g_VideoTextModeMemory[dwStart++] = 0;
    }
}
