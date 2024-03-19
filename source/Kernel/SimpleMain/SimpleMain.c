#include "IO/screen.h"
#include "Interupt/IntExcept.h"
#include "Interupt/debug.h"
int SimpleMain(void)
{
    VTextClear();
    VTextPutString("[INFO] Welcome to SimpleOS world!\r\n", VTEXT_COLOR_INFO);
    VTextPutString("[INFO] Start initializing the KERNEL.\r\n", VTEXT_COLOR_INFO);
    InstallIDT();
    __asm sti
    // VTextClear();
    // KERNEL_ASSERT(0 == 1)
    while (1)
    {
        __asm hlt
    }
}