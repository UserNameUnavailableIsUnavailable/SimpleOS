#include <Memory/PageAttributes.h>
#include <Memory/PrimitiveMemoryManagement.h>
#include <Memory/PageScheme.h>
#include <IntExcept/Debug.h>
#include <Utility/string.h>
/*
@brief 分配若干页内存
@param dwVirtualAddress
@param dwControlBits
@return 如果分配成功，返回 PAGE_ALLOCATE_SUCCESS，否则返回 PAGE_ALLOCATE_FAIL
*/

DWORD __cdecl KernelPageAllocate(DWORD_PTR dwVirtualAddress, DWORD dwControlBits)
{
    DWORD dwPDEIndex = RESOLVE_PDE_INDEX(dwVirtualAddress);
    DWORD dwPTEIndex = RESOLVE_PTE_INDEX(dwVirtualAddress);
    dwControlBits &= PTE_WRITEABLE | PTE_USER; // 只保留 PTE.RW、PTE.US 两个控制位
    KERNEL_ASSERT(RESOLVE_INPAGE_OFFSET(dwVirtualAddress) == 0) // 起始地址必须按页对齐
    /* PDE 引用了某张页表（PDE.PS = 0），PDE.PS 置 1 可直接访问到该页表，操作页表完成后还需要恢复 PDE.PS 为 0 */
    /* 检查 PDE 是否有引用的页表 */
    if ((g_lpvPageDirectory[dwPDEIndex] & PDE_PRESENT) == 0) // PDE.P = 0，说明页表不存在，需要先创建页表
    {
        DWORD dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_dwaPrimitiveMemoryPoolBitmap); // 从物理内存池中分出一页物理页框
        if (dwBitOffset == PRIMITIVE_MEMORY_BITMAP_INVALID_OFFSET) return KERNEL_PAGE_ALLOCATE_FAIL;
        g_dwMemoryPoolBitmapSearchIndex = (dwBitOffset + 32) / 32; // 更新查询索引（下次查询向前查找的 DWORD 个数）
        DWORD_PTR dwlpFrame = (g_dwPrimitiveMemoryPoolBase + (dwBitOffset << 12)); // 页框物理地址
        g_lpvPageDirectory[dwPDEIndex] = dwlpFrame | PDE_PRESENT | PDE_WRITEABLE; // 创建页目录项
        memset((LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, dwPDEIndex, 0), 0, 4096); // 访问页目录项对应的页表
    }
    DWORD dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_dwaPrimitiveMemoryPoolBitmap); // 从物理内存池中分出一页物理页框
    if (dwBitOffset == PRIMITIVE_MEMORY_BITMAP_INVALID_OFFSET) return KERNEL_PAGE_ALLOCATE_FAIL;
    g_dwMemoryPoolBitmapSearchIndex = (dwBitOffset + 32) >> 5; // 更新查询索引（下次查询向前查找的 DWORD 个数）
    DWORD_PTR dwlpFrame = (g_dwPrimitiveMemoryPoolBase + (dwBitOffset << 12)); // 页框物理地址
    PageTableEntry* pte = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, dwPDEIndex, (dwPTEIndex << 2)); // 用于访问页表项的虚拟地址
    *pte = dwlpFrame | PTE_PRESENT; // 设置页表项
    return KERNEL_PAGE_ALLOCATE_SUCCESS;
}