#include "Memory/AddressRangeDescriptor.h"
#include "Memory/PrimitiveMemoryManagement.h"
#include "Interupt/debug.h"
#include "IO/screen.h"

BOOL g_isPrimitiveMemoryPoolBitmapEnabled = FALSE;
LPVOID g_lpPrimitiveMemoryPoolBase = NULL;
volatile DWORD g_dwaPrimitiveMemoryPoolBitmap[PRIMITIVE_MEMORY_BITMAP_SIZE] = { 0 };
volatile DWORD g_dwMemoryPoolBitmapSearchIndex = PRIMITIVE_MEMORY_BITMAP_SIZE; // 用于加快查找速度的索引
/*
@brief 开辟原始内存池。
@param lpMemoryAddressMap 内存地址图基址
@return 内存池中包含的页面数量
@note 开辟大小为 2 MiB 的原始内存池（必须为连续的物理内存块），返回值即原始内存池实际包含的页面数（512 个页面）
*/
void CreatePrimitiveMemoryPool(LPMemoryAddressMap lpMemoryAddressMap)
{
    while (lpMemoryAddressMap->dwType != 0) 
    {
        if (lpMemoryAddressMap->dwType == 1 && lpMemoryAddressMap->dwBaseAddrLow >= 0x100000 && lpMemoryAddressMap->dwLengthLow >= 2 * 1024 * 1024) // 找到实模式 1MiB 以外的第一块可用的 2 MiB 连续物理内存
        {
            /*
                在开辟内存块后，修改 ARDS，从中减去 2 MiB 空间，基址后移 2 MiB
            */
            g_lpPrimitiveMemoryPoolBase = (LPVOID)lpMemoryAddressMap->dwBaseAddrLow; // 内存池基址
            lpMemoryAddressMap->dwLengthLow -= 2 * 1024 * 1024; // 长度减去 2 MiB
            lpMemoryAddressMap->dwBaseAddrLow += 2 * 1024 * 1024; // 该段内存基址后移 2 MiB
            g_isPrimitiveMemoryPoolBitmapEnabled = TRUE; // 位图使能
            break;
        }     
        lpMemoryAddressMap++;
    }
    KERNEL_ASSERT(g_lpPrimitiveMemoryPoolBase && g_isPrimitiveMemoryPoolBitmapEnabled) // 必须要能够正确初始化原始内存池
    for (int i = 0; i < sizeof(g_dwaPrimitiveMemoryPoolBitmap); i++)
    {
        g_dwaPrimitiveMemoryPoolBitmap[i] = 0xFFFFFFFF; // 设置为可用
    }
    VTextPutString("[OK] Successfully creates primitive memory pool.\r\n", VTEXT_COLOR_OK);
}