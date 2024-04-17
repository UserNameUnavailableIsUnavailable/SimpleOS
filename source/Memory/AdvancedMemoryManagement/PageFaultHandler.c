#include <Memory/PrimitiveMemoryManagement.h>
#include <Memory/AdvancedMemoryManagement.h>
#include <IntExcept/Debug.h>
#include <Utility/string.h>
#include <Utility/intrinsic.h>

DWORD PageFaultHandler(DWORD dwPrivilegeLevel)
{
    DWORD_PTR cr2 = __readcr2();
    DWORD dwStatus;
    if (RESOLVE_PDE_INDEX(cr2) == 1023) /* 页表缺页 */
    {
        g_PageDirectory[RESOLVE_PTE_INDEX(cr2)] |= PDE_ALLOCATED; /* 允许物理页框分配 */
        dwStatus = PhysicalFrameAllocate((LPVOID)cr2, PTE_WRITEABLE); /* 分配物理页框 */
        KERNEL_ASSERT(dwStatus == MEMORY_ALLOCATE_SUCCESS);
        /* 设置页表信息 */
        g_PageTableInfo[RESOLVE_PTE_INDEX(cr2)].scPageTableEntriesInUse = 0;
        g_PageTableInfo[RESOLVE_PTE_INDEX(cr2)].sFirstAvailableEntry = 0;
    }
    else /* 一般缺页 */
    {
        PageTableEntry* lpPTE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, RESOLVE_PDE_INDEX(cr2), RESOLVE_PTE_INDEX(cr2) * 4); /* 该页所需的 PTE */
        if ((*lpPTE & PTE_ALLOCATED) == 0) return MEMORY_ALLOCATE_PTE_UNALLOCATED;
        dwStatus = PhysicalFrameAllocate((LPVOID)cr2, PTE_WRITEABLE);
    }
    return dwStatus;
}