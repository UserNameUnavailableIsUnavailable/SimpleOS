#include <Memory/AddressRangeDescriptor.h>
#include <Memory/PrimitiveMemoryManagement.h>
#include <Memory/PageScheme.h>
#include <IntExcept/Debug.h>
#include <IO/VideoTextMode.h>
DWORD_PTR g_dwPrimitiveMemoryPoolBase = 0;
volatile DWORD g_dwaPrimitiveMemoryPoolBitmap[PRIMITIVE_MEMORY_BITMAP_SIZE] = { 0 };
volatile DWORD g_dwMemoryPoolBitmapSearchIndex = PRIMITIVE_MEMORY_BITMAP_SIZE; // 用于加快查找速度的索引
volatile PageDirectoryEntry *g_lpvPageDirectory = (LPVOID)KERNEL_PAGE_DIRECTORY_BASE; // 页目录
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
        if (lpMemoryAddressMap->dwType == 1 && lpMemoryAddressMap->dwlpBaseAddrLow >= 0x100000 && lpMemoryAddressMap->dwLengthLow >= 2 * 1024 * 1024) // 找到实模式 1MiB 以外的第一块可用的 2 MiB 连续物理内存
        {
            /*
                在开辟内存块后，修改 ARDS，从中减去 2 MiB 空间，基址后移 2 MiB
            */
            g_dwPrimitiveMemoryPoolBase = lpMemoryAddressMap->dwlpBaseAddrLow; // 内存池基址
            lpMemoryAddressMap->dwLengthLow -= 2 * 1024 * 1024; // 长度减去 2 MiB
            lpMemoryAddressMap->dwlpBaseAddrLow += 2 * 1024 * 1024; // 该段内存基址后移 2 MiB
            break;
        }     
        lpMemoryAddressMap++;
    }
    /* 内存池必须正确初始化，且内存池基址最后 12 位必须为 0 */
    KERNEL_ASSERT(g_dwPrimitiveMemoryPoolBase != 0 && ((g_dwPrimitiveMemoryPoolBase & 0xFFF) == 0))
    for (int i = 0; i < sizeof(g_dwaPrimitiveMemoryPoolBitmap); i++)
    {
        g_dwaPrimitiveMemoryPoolBitmap[i] = 0xFFFFFFFF; // 设置为可用
    }
    VideoTextModePutString("[OK] Successfully creates primitive memory pool.\r\n", VIDEO_TEXT_MODE_COLOR_OK);
}