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
    DWORD dwBitOffset;
    for (int i = 0; i < 514; i++)
    {
        dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_dwaPrimitiveMemoryPoolBitmap);
        g_dwMemoryPoolBitmapSearchIndex = (dwBitOffset + 32) / 32;
        if (dwBitOffset != INVALID_OFFSET)
        {
            VTextPrintFormatted("bit offset = %d, index = %u\r\n", VTEXT_COLOR_OK, dwBitOffset, g_dwMemoryPoolBitmapSearchIndex);
        }
        else
        {
            VTextPrintFormatted("bit offset = %d, index = %u\r\n", VTEXT_COLOR_ERR, dwBitOffset, g_dwMemoryPoolBitmapSearchIndex);
        }
    }
    DWORD dwDwordOffset;
    dwDwordOffset = ReleaseOccupiedBit(500, g_dwaPrimitiveMemoryPoolBitmap);
    g_dwMemoryPoolBitmapSearchIndex = MAX(dwDwordOffset + 1, g_dwMemoryPoolBitmapSearchIndex);
    dwDwordOffset = ReleaseOccupiedBit(510, g_dwaPrimitiveMemoryPoolBitmap);
    g_dwMemoryPoolBitmapSearchIndex = MAX(dwDwordOffset + 1, g_dwMemoryPoolBitmapSearchIndex);
    dwDwordOffset = ReleaseOccupiedBit(400, g_dwaPrimitiveMemoryPoolBitmap);
    g_dwMemoryPoolBitmapSearchIndex = MAX(dwDwordOffset + 1, g_dwMemoryPoolBitmapSearchIndex);
    dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_dwaPrimitiveMemoryPoolBitmap); // 尝试分配
    if (dwBitOffset != INVALID_OFFSET)
    {
        VTextPrintFormatted("bit offset = %d, index = %u\r\n", VTEXT_COLOR_OK, dwBitOffset, g_dwMemoryPoolBitmapSearchIndex);
    }
    else
    {
        VTextPrintFormatted("bit offset = %d, index = %u\r\n", VTEXT_COLOR_ERR, dwBitOffset, g_dwMemoryPoolBitmapSearchIndex);
    }
    // __asm sti
    // VTextClear();
    // KERNEL_ASSERT(0 == 1)
    while (1)
    {
        __asm hlt
    }
}