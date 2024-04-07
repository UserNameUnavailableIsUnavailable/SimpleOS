#include <IO/VideoTextMode.h>
#include <Memory/PageScheme.h>

/*
@brief 将整个显存文本段清零
@param void
@return void
*/
void __cdecl VideoTextModeClearScreen(void)
{
    VideoTextModePositionCursor(0);
    for (int _ = 0; _ < KERNEL_VIDEO_TEXT_MODE_SIZE; _ += 2)
    {
        *((LPWORD)(KERNEL_VIDEO_TEXT_MODE_BASE + _)) = 0;
    }
}