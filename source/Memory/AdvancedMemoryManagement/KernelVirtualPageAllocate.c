#include <Memory/PrimitiveMemoryManagement.h>
#include <Memory/AdvancedMemoryManagement.h>
#include <Utility/string.h>

/*
@brief 为内核分配虚拟页面
@param ncPages 需要的虚拟页面数量
@return 虚拟页面起始地址，若分配失败则返回 NULL
@note PTE 第 9 位置为 1，P 位置 0
*/

LPVOID __cdecl KernelVirtualPageAllocate(int ncPages)
{
    LPVOID lpAllocatedPage = NULL; // 分配的虚拟地址
    PageTableEntry* lpPageTableEntry = NULL; // 页面 PTE 的地址
    for (int nPDEIndex = 768; nPDEIndex < 1023; nPDEIndex++)
    {
        int ncContiguousPages = 0;
        if ((g_PageDirectory[nPDEIndex] & PDE_PRESENT) != 0 && 1024 - g_PageTableInfo[nPDEIndex].sFirstAvailableEntry > ncPages) // 可能存在可分配的连续虚拟页面
        {
            /* 分配 PTE */
            lpAllocatedPage = (LPVOID)GENERATE_VIRTUAL_ADDRESS(nPDEIndex, g_PageTableInfo[nPDEIndex].sFirstAvailableEntry, 0); // 页面虚拟地址
            lpPageTableEntry = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, nPDEIndex, g_PageTableInfo[nPDEIndex].sFirstAvailableEntry * 4); // PTE 虚拟地址
            g_PageTableInfo[nPDEIndex].sFirstAvailableEntry++;
            break;
        }
        else if ((g_PageDirectory[nPDEIndex] & PDE_PRESENT) == 0) // 当前页表缺失，创建页表
        {
            DWORD dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_bmPrimitiveMemoryPool); // 从物理内存池中分出一页物理页框
            if (dwBitOffset == MEMORY_BITMAP_INVALID_OFFSET) return NULL; // 无可用物理页面
            g_dwMemoryPoolBitmapSearchIndex = (dwBitOffset + 32) / 32; // 更新查询索引（下次查询向前查找的 DWORD 个数）
            DWORD_PTR dwlpFrame = ((DWORD_PTR)g_lpPrimitiveMemoryPool + dwBitOffset * 4096 ); // 页框物理地址
            g_PageDirectory[nPDEIndex] = dwlpFrame | PDE_PRESENT | PDE_WRITEABLE; // 在页目录中记录该页表的 PDE
            memset((LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, nPDEIndex, 0), 0, 4096); // 将创建的页表清空
            /* 初始化页表信息 */
            g_PageTableInfo[nPDEIndex].scPageTableEntriesInUse = 0;
            g_PageTableInfo[nPDEIndex].sFirstAvailableEntry = 0;
            /* 配置 PTE */
            lpAllocatedPage = (LPVOID)GENERATE_VIRTUAL_ADDRESS(nPDEIndex, g_PageTableInfo[nPDEIndex].sFirstAvailableEntry, 0); // 页面虚拟地址
            lpPageTableEntry = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, nPDEIndex, g_PageTableInfo[nPDEIndex].sFirstAvailableEntry * 4); // PTE 虚拟地址
            g_PageTableInfo[nPDEIndex].sFirstAvailableEntry++;
            break;
        }
    }
    if (!lpAllocatedPage || !lpPageTableEntry)
    {
        return NULL;
    }
    *lpPageTableEntry = PTE_ALLOCATED; // 分配该页
    return lpAllocatedPage; // 分配的虚拟页面地址
}