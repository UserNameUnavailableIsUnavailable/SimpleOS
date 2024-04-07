#define _8253_
#include "IntExcept/Clock.h"
#include "Utility/intrinsic.h"
#include "IO/VideoTextMode.h"

void InitializePIT(void)
{
    __outbyte(PIT_CONTROL_WORD_PORT, PIT_COUNTER0_SELECTOR | PIT_COUNTER0_RW_MODE | PIT_COUNTER0_MODE);
    __outbyte(PIT_COUNTER0_PORT, (BYTE)PIT_COUNTER0_INIT_VALUE); // 低 8 位
    __outbyte(PIT_COUNTER0_PORT, (BYTE)(PIT_COUNTER0_INIT_VALUE) >> 8); // 高 8 位
    VideoTextModePutString(
        "[OK] Successfully initialize clock interupt.\r\n",
        VIDEO_TEXT_MODE_COLOR_OK
    );
}