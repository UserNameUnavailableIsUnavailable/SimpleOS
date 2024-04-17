#include <Memory/PrimitiveMemoryManagement.h>
#include <IntExcept/Debug.h>
#include <IO/VideoTextMode.h>
#include <Utility/string.h>

LPVOID g_lpPrimitiveMemoryPool = NULL;
DWORD g_bmPrimitiveMemoryPool[PRIMITIVE_MEMORY_BITMAP_SIZE] = { 0 };
DWORD g_dwMemoryPoolBitmapSearchIndex = PRIMITIVE_MEMORY_BITMAP_SIZE; /* 用于加快查找速度的索引 */
PageTableInfo g_PageTableInfo[1024]; /* 记录每张页表中使用的表项数量，负数表示页表无效 */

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
        if (lpMemoryAddressMap->dwType == 1 && lpMemoryAddressMap->dwlpBaseAddrLow >= 0x100000 && lpMemoryAddressMap->dwLengthLow >= 2 * 1024 * 1024) /* 找到实模式 1MiB 以外的第一块可用的 2 MiB 连续物理内存 */
        {
            g_lpPrimitiveMemoryPool = (LPVOID)(lpMemoryAddressMap->dwlpBaseAddrLow); /* 内存池基址 */
            break;
        }     
        lpMemoryAddressMap++;
    }
    /* 内存池必须正确初始化，且内存池基址非 NULL */
    KERNEL_ASSERT(g_lpPrimitiveMemoryPool != 0 && g_lpPrimitiveMemoryPool);
    /* 物理内存池位图初始化，全部置为 1 表示可用 */
    memset(g_bmPrimitiveMemoryPool, 0xFF, sizeof(g_bmPrimitiveMemoryPool));
    /* BootLoader 中曾将页目录 0 号 PDE 指向 768 号页表，进入内核后需要清除 */
    g_PageDirectory[0] = 0;
    /* 配置页表信息结构体，记录每个页表此时的状态 */
    memset(g_PageTableInfo, 0xFF, 768 * sizeof(PageTableInfo)); /* 0 ~ 767 页表未使用，查询索引及页表使用中 PTE 数量设置为负数 */
    memset(g_PageTableInfo + 769, 0xFF, 254 * sizeof(PageTableInfo)); /* 769 ~ 1022 页表未使用，查询索引及使用中 PTE 数量设为负数 */
    /* 768 号页表中 0 ~ 255 PTE 倍占用，用于映射实模式 1 MiB 内存空间 */
    g_PageTableInfo[768].sFirstAvailableEntry = 256; /* 768 号页表已经占用 0 ~ 255 号 PTE */
    g_PageTableInfo[768].scPageTableEntriesInUse = 256; /* 768 号页表 256 ~ 1023 号 PTE 可用 */
    VideoTextModePutString("[OK] Successfully initializes primitive memory pool.\r\n", VIDEO_TEXT_MODE_COLOR_OK);
}