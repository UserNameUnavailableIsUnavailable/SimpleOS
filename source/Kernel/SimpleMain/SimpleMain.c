#include "IO/screen.h"
#include "Interupt/IntExcept.h"
#include "Interupt/debug.h"
#include "Memory/PrimitiveMemoryManagement.h"

int SimpleMain(void)
{
    VTextClear();
    VTextPutString("[INFO] Welcome to SimpleOS world!\r\n", VTEXT_COLOR_INFO);
    VTextPutString("[INFO] Start initializing the KERNEL.\r\n", VTEXT_COLOR_INFO);
    InstallIDT();
    QueryMemoryInfo(MEMORY_ADDRESS_MAP_BASE);
    CreatePrimitiveMemoryPool(MEMORY_ADDRESS_MAP_BASE);
    int offset = PrimitivePageAllocate();
    VTextPrintFormatted("[OK] Successfully allocates one page bit with offset: %d\r\n", VTEXT_COLOR_OK, offset);
    offset /= 32;
    VTextPrintFormatted("[INFO] Affected dword: %x\r\n", VTEXT_COLOR_INFO, g_bPrimitiveMemoryPoolBitmap[offset]);
    // __asm sti
    // VTextClear();
    // KERNEL_ASSERT(0 == 1)
    while (1)
    {
        __asm hlt
    }
}