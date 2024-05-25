#include <Kernel/GlobalData.h>
#include <Memory/Paging.h>
#include <IntExcept/Debug.h>
#include <Utility/CLib.h>
#include <Utility/intrinsic.h>

/*
@brief 处理缺页故障
@param `dwPrivilegeLevel` 缺页故障发生的特权级
@return 状态码
*/
DWORD HandlePageFault(DWORD dwPrivilegeLevel)
{
    DWORD_PTR dwCR2 = READ_CR2_32();
    DWORD dwStatus;
    DWORD dwPDEIndex = RESOLVE_PDE_INDEX(dwCR2);
    DWORD dwPTEIndex = RESOLVE_PTE_INDEX(dwCR2);
    /* 访问内核地址范围缺页发生时，对页目录和页表的操作都是针对主控页目录进行的 */
    if (dwPDEIndex < 768) /* 用户缺页 */
    {
        /* 在用户页表中注册缺失的页 */
        LPPageTableEntry lpPageTableEntry = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, dwPDEIndex, dwPTEIndex * 4); /* 需要填补的页目录项 */
        if ((*lpPageTableEntry & PTE_ALLOCATED) == 0) /* 该页内存未分配 */
        {
            return PAGE_FAULT_UNALLOCATED; /* 虚拟页面必须提前分配 */
        }
        *lpPageTableEntry |= PTE_USER; /* 用户页表项 */
        dwStatus = AllocateFrame(lpPageTableEntry); /* 为用户分配物理页框 */
    }
    else if (dwPDEIndex < 1022) /* 内核空间发生缺页 */
    {
        LPPageDirectoryEntry lpUserPDE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, 1023, dwPDEIndex * 4); /* 用户 PDE */
        LPPageDirectoryEntry lpKernelPDE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1022, 1022, dwPDEIndex * 4); /* 内核 PDE */
        KERNEL_ASSERT((*lpKernelPDE >> 12) == (*lpUserPDE >> 12) || (*lpUserPDE & PDE_PRESENT) == 0, "User's page directory inconsistent with kernel's page directory.\r\n"); /* 若用户 PDE 有效，则其中记录的物理页框号必须和内核 PDE 完全一致 */
        LPPageTableEntry lpKernelPTE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1022, dwPDEIndex, dwPTEIndex * 4); /* 根据内核目录找到页表项对应的线性地址 */
        if ((*lpKernelPTE & PTE_PRESENT)) /* 内核页表中该页并未缺失，说明缺页是由于内核目录和用户目录未同步导致的 */
        {
            *lpUserPDE = *lpKernelPDE; /* 内核页目录项填补用户页目录项 */
        }
        else if ((*lpKernelPTE & PTE_ALLOCATED)) /* 内核页表中页表项缺失，且该项已经分配 */
        {
            dwStatus = AllocateFrame(lpKernelPTE); /* 为发生缺页的地址分配物理页框 */
            *lpUserPDE = *lpKernelPDE; /* 内核页目录项填补用户页目录项 */
        }
        else /* 访问的页面未预分配 */
        {
            return PAGE_FAULT_UNALLOCATED;
        }
    }
    /* 内核页表发生缺页 */
    else if (dwPDEIndex == 1022)
    {
        KERNEL_ASSERT(dwPTEIndex >= 768, "Page table entry does not belong to kernel space.\r\n");
        LPPageTableEntry lpKernelPDE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1022, 1022, dwPTEIndex * 4); /* 内核 PDE */
        *lpKernelPDE |= PDE_WRITEABLE;
        KERNEL_ASSERT(FRAME_ALLOCATE_SUCCESS == AllocateFrame(lpKernelPDE), "Fails to allocate physical frame for kernel.\r\n"); /* 分配物理页框，内核分配必须成功 */
        memset((LPVOID)(dwCR2 & 0xFFFFF000), 0, PAGE_SIZE); /* 页表必须清零 */
    }
    /* 用户页表发生缺页 */
    else if (dwPDEIndex == 1023)
    {
        KERNEL_ASSERT(dwPTEIndex < 768, "Page table entry does not belong to user space.\r\n");
        LPPageTableEntry lpUserPDE = (LPVOID)GENERATE_VIRTUAL_ADDRESS(1023, 1023, dwPTEIndex * 4); /* 用户 PTE */
        *lpUserPDE |= PDE_WRITEABLE | PDE_USER; /* 用户页表的 PDE 需要设置成 PTE_USER，否则会触发异常 */
        KERNEL_ASSERT(AllocateFrame(lpUserPDE) == FRAME_ALLOCATE_SUCCESS, "Physical memory pool runs out.\r\n");
        memset((LPVOID)(dwCR2 & 0xFFFFF000), 0, PAGE_SIZE);
    }
    if (dwStatus == FRAME_ALLOCATE_INSUFFICIENT)
    {
        return PAGE_FAULT_INSUFFICIENT;
    }
    return PAGE_FAULT_SUCCESS;
}