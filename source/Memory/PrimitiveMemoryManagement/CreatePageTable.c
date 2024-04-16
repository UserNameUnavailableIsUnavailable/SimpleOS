#include <Memory/PageAttributes.h>
#include <Memory/PrimitiveMemoryManagement.h>
#include <Memory/PageScheme.h>
#include <IntExcept/Debug.h>
#include <Utility/string.h>

/*
@brief 创建页表
@param dwPDEIndex 缺失页表对应的 PDE 表项
@param dwControlBits PDE 控制位
@return 分配页面状态码
*/

DWORD CreatePageTable(int nPDEIndex, DWORD dwControlBits)
{
    DWORD dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_bmPrimitiveMemoryPool); // 从物理内存池中分出一页物理页框
    if (dwBitOffset == MEMORY_BITMAP_INVALID_OFFSET) return KERNEL_ALLOCATE_PHYSICAL_MEMORY_INSUFFICIENT; // 无可用物理页面
    g_dwMemoryPoolBitmapSearchIndex = (dwBitOffset + 32) / 32; // 更新查询索引（下次查询向前查找的 DWORD 个数）
    DWORD_PTR dwlpFrame = ((DWORD_PTR)g_lpPrimitiveMemoryPool + dwBitOffset * 4096 ); // 页框物理地址
    g_PageDirectory[nPDEIndex] = dwlpFrame | PDE_PRESENT | PDE_WRITEABLE; // 在页目录中记录该页表的 PDE
    memset((LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, nPDEIndex, 0), 0, 4096); // 将创建的页表清空
    /* 初始化页表信息 */
    g_PageTableInfo[nPDEIndex].scPageTableEntriesInUse = 0;
    g_PageTableInfo[nPDEIndex].sFirstAvailableEntry = 0;
}