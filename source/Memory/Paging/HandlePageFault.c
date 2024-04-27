#include <Kernel/GlobalData.h>
#include <Memory/Paging.h>
#include <IntExcept/Debug.h>
#include <Utility/string.h>
#include <Utility/intrinsic.h>

/*
@brief 处理缺页故障
@param `dwPrivilegeLevel` 缺页故障发生的特权级
@return 状态码
*/
DWORD HandlePageFault(DWORD dwPrivilegeLevel)
{
    DWORD_PTR dwCR2 = __readcr2();
    DWORD dwStatus;
    /* 缺页发生时，对页目录和页表的操作都是针对主控页目录进行的 */
    if (RESOLVE_PDE_INDEX(dwCR2) == 1023 && RESOLVE_PTE_INDEX(dwCR2) >= 768) /* 内核页表缺页，cr2 中高 20 位存放虚拟页号，低 12 位存放缺页故障原因 */
    {
        g_PageDirectory[RESOLVE_PTE_INDEX(dwCR2)] |= PDE_ALLOCATED; /* 允许物理页框分配 */
        dwStatus = AllocateFrame((LPVOID)dwCR2); /* 分配物理页框 */
        if (dwStatus == FRAME_ALLOCATE_SUCCESS)
        {
            memset ((LPVOID)(dwCR2 & 0xFFFFF000), 0, 4096); /* 页表必须清零 */
            dwStatus = PAGE_FAULT_SUCCESS;
        }
        else if (dwStatus == FRAME_ALLOCATE_INSUFFICIENT)
        {
            dwStatus = PAGE_FAULT_INSUFFICIENT;
        }
        DWORD dwCR3 = __readcr3(); /* 读取当前 CR3 */
        g_PageDirectory[0] = (dwCR3 & 0xFFFFF000) | PTE_WRITEABLE | PTE_PRESENT; /* 在主控页目录中注册为 PDE */
        g_UserPageTable[RESOLVE_PTE_INDEX(dwCR2)] = g_PageDirectory[RESOLVE_PDE_INDEX(dwCR2)];
    }
    /* 对于一般性缺页，为缺失的页面在页表中注册一个 PTE，此过程中还可能触发一次页表缺页，相当于递归地实现缺页中断处理 */
    else /* 一般缺页，无需初始化 */
    {
        PageTableEntry* lpPTE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, RESOLVE_PDE_INDEX(dwCR2), RESOLVE_PTE_INDEX(dwCR2) * 4); /* 该页所需的 PTE */
        if ((*lpPTE & PTE_ALLOCATED) == 0) return PAGE_FAULT_UNALLOCATED;
        dwStatus = AllocateFrame((LPVOID)dwCR2);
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