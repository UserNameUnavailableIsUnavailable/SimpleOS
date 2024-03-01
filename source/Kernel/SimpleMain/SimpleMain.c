#include "IO/screen.h"
#include "Interupt/IntExcept.h"
int SimpleMain(void)
{
    VTextClear();
    VTextPutString("[INFO] Welcome to SimpleOS world!\r\n", VTEXT_FOREGROUND_GREEN | VTEXT_FOREGROUND_BRIGHT | VTEXT_BACKGROUND_BLACK);
    VTextPutString("[INFO] Start initializing the KERNEL.\r\n", VTEXT_FOREGROUND_CYAN | VTEXT_FOREGROUND_BRIGHT | VTEXT_BACKGROUND_BLACK);
    InstallIDT();
    __asm__("sti");
    // int* ptr = (int*)0xD0000000;
//   *ptr = 5;
    while (1)
    {
        // __asm__("hlt");
    }
}