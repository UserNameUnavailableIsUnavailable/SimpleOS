#include <Memory/PrimitiveMemoryManagement.h>
#include <Memory/AdvancedMemoryManagement.h>
#include <IntExcept/Debug.h>
#include <Utility/string.h>
#include <Utility/intrinsic.h>

/*
@brief 处理缺页故障
@dwPrivilegeLevel 缺页故障发生的特权级
@return 状态码
*/
DWORD HandlePageFault(DWORD dwPrivilegeLevel)
{
    DWORD_PTR cr2 = __readcr2();
    DWORD dwStatus;
    if (RESOLVE_PDE_INDEX(cr2) == 1023) /* 页表缺页，cr2 中高 20 位存放虚拟页号，低 12 位存放缺页故障原因 */
    {
        g_PageDirectory[RESOLVE_PTE_INDEX(cr2)] |= PDE_ALLOCATED; /* 允许物理页框分配 */
        dwStatus = AllocateFrame((LPVOID)cr2); /* 分配物理页框 */
        if (dwStatus == FRAME_ALLOCATE_SUCCESS)
        {
            memset ((LPVOID)(cr2 & 0xFFFFF000), 0, 4096); /* 页表必须清零 */
            dwStatus = PAGE_FAULT_SUCCESS;
        }
        else if (dwStatus == FRAME_ALLOCATE_INSUFFICIENT)
        {
            dwStatus = PAGE_FAULT_INSUFFICIENT;
        }
    }
    else /* 一般缺页，无需初始化 */
    {
        PageTableEntry* lpPTE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, RESOLVE_PDE_INDEX(cr2), RESOLVE_PTE_INDEX(cr2) * 4); /* 该页所需的 PTE */
        if ((*lpPTE & PTE_ALLOCATED) == 0) return PAGE_FAULT_UNALLOCATED;
        dwStatus = AllocateFrame((LPVOID)cr2);
        if (dwStatus == FRAME_ALLOCATE_SUCCESS)
        {
            dwStatus = PAGE_FAULT_SUCCESS; /* 成功处理缺页故障 */
        }
        else if (dwStatus == FRAME_ALLOCATE_INSUFFICIENT)
        {
            dwStatus = PAGE_FAULT_INSUFFICIENT; /* 物理内存空间不足 */
        }
    }
    return dwStatus;
}