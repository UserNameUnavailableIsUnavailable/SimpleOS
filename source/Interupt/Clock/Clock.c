#define _8253_
#include "Interupt/Clock.h"
#include "Util/intrin.h"
#include "IO/screen.h"

void InitializePIT(void)
{
    __outbyte(PIT_CONTROL_WORD_PORT, PIT_COUNTER0_SELECTOR | PIT_COUNTER0_RW_MODE | PIT_COUNTER0_MODE);
    __outbyte(PIT_COUNTER0_PORT, (BYTE)PIT_COUNTER0_INIT_VALUE); // 低 8 位
    __outbyte(PIT_COUNTER0_PORT, (BYTE)(PIT_COUNTER0_INIT_VALUE) >> 8); // 高 8 位
    VTextPutString(
        "[OK] Successfully initialize clock interupt.\r\n",
        VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_GREEN | VTEXT_FOREGROUND_BRIGHT
    );
}