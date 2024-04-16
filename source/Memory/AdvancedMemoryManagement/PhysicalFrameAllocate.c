#include <Memory/PrimitiveMemoryManagement.h>
#include <Memory/AdvancedMemoryManagement.h>
#include <IntExcept/Debug.h>
#include <Utility/string.h>

/*
@brief 分配物理页框
@param lpVirtualPage 为页框分配的虚拟地址，忽略末尾 12 位
@param dwControlBits 页框的属性控制位
@return 如果分配成功，返回 PAGE_ALLOCATE_SUCCESS，否则返回 PAGE_ALLOCATE_FAIL
*/
DWORD __cdecl PhysicalFrameAllocate(LPVOID lpVirtualPage, DWORD dwControlBits)
{
    DWORD dwPDEIndex = RESOLVE_PDE_INDEX((DWORD_PTR)lpVirtualPage);
    DWORD dwPTEIndex = RESOLVE_PTE_INDEX((DWORD_PTR)lpVirtualPage);
    dwControlBits &= PTE_WRITEABLE | PTE_USER; // 只保留 PTE.RW、PTE.US 两个控制位
    PageDirectoryEntry* lpPDE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, 1023, dwPDEIndex * 4); // 访问页目录项的虚拟地址
    if ((*lpPDE & PDE_PRESENT) == 0) return MEMORY_ALLOCATE_PAGE_TABLE_NOT_PRESENT; // 页表缺失
    PageTableEntry* lpPTE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, dwPDEIndex, (dwPTEIndex * 4)); // 用于访问页表项的虚拟地址
    if ((*lpPTE & PTE_PRESENT) != 0) return MEMORY_ALLOCATE_PTE_IN_USE; // PTE 正被使用
    DWORD dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_bmPrimitiveMemoryPool); // 从物理内存池中分出一页物理页框
    if (dwBitOffset == MEMORY_BITMAP_INVALID_OFFSET) return MEMORY_ALLOCATE_PHYSICAL_MEMORY_INSUFFICIENT; // 物理内存不足
    g_dwMemoryPoolBitmapSearchIndex = (dwBitOffset + 32) / 32; // 更新查询索引（下次查询向前查找的 DWORD 个数）
    DWORD_PTR dwlpFrame = ((DWORD_PTR)g_lpPrimitiveMemoryPool + dwBitOffset * 4096); // 页框物理地址
    *lpPTE = dwlpFrame | PTE_PRESENT | dwControlBits; // 设置页表项
    return MEMORY_ALLOCATE_SUCCESS;
}