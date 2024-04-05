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
    int offset;
    for (int i = 0; i < 513; i++)
    {
        offset = PrimitivePageAllocate();
        if (offset != -1)
        {
            VTextPrintFormatted("offset = %d, index = %u\r\n", VTEXT_COLOR_OK, offset, g_dwMemoryPoolBitmapSearchIndex);
        }
        else
        {
            VTextPrintFormatted("offset = %d, index = %u\r\n", VTEXT_COLOR_ERR, offset, g_dwMemoryPoolBitmapSearchIndex);
        }
    }
    // __asm sti
    // VTextClear();
    // KERNEL_ASSERT(0 == 1)
    while (1)
    {
        __asm hlt
    }
}