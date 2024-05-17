#include <IO/VideoTextMode.h>

void VideoTextModeSetColor(int nColor)
{
    g_VideoTextModeColor = nColor & 0xFF00;
}