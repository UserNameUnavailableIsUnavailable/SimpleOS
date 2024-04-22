#include <IO/VideoTextMode.h>
#include <Kernel/GlobalData.h>
#include <Memory/Primitive.h>

/*
@brief 将整个显存文本段清零
@param void
@return void
*/
void __cdecl VideoTextModeClearScreen(void)
{
    VideoTextModePositionCursor(0);
    for (int _ = 0; _ < KERNEL_VIDEO_TEXT_MODE_SIZE / sizeof(WORD); _ ++)
    {
        g_VideoTextModeMemory[_] = 0;
    }
}