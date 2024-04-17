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
    LPVOID lpAllocatedPage = NULL; /* 分配的虚拟地址 */
    PageTableEntry* lpPageTableEntry = NULL; /* 页面 PTE 的地址 */
    /* 分页后，页表在逻辑上是连续的 */
    int nBegin = 0;
    int nEnd = 0;
    BOOL bSuccess = FALSE;
    /* 遍历页表，此过程中若页表缺失，则会触发 #PF，由中断处理程序补充该页表的定义 */
    while (nBegin < KERNEL_PAGE_TABLE_ENTRY_COUNT && nEnd < KERNEL_PAGE_TABLE_ENTRY_COUNT) /* 内核页表一共 255 * 1024 个表项 */
    {
        
        if (nEnd - nBegin == ncPages)
        {
            bSuccess = TRUE;
            break; /* 找到了可连续分配的页面 */
        }
        else
        {
            if (0 == (g_KernelPageTable[nEnd] & (PTE_PRESENT | PTE_ALLOCATED))) /* 页面可分配 */
            {
                nEnd++; /* 下次验证的页面 */
            }
            else /* 页面不可分配 */
            {
                nEnd++;
                nBegin = nEnd; /* 同时指向下个待检测位置 */
            }
        }
    }
    if (!bSuccess) return NULL; /* 连续虚拟页面数量不足 */
    /* 找到连续的虚拟页面，预分配 */
    LPVOID lpRet = (LPVOID)GENERATE_VIRTUAL_ADDRESS(768 + nBegin / 1024, nBegin % 1024, 0); /* 由 PTE 序号得到 PTE 对应的虚拟地址 */
    while (nBegin < nEnd)
    {
        g_KernelPageTable[nBegin] |= PTE_ALLOCATED; /* 分配虚拟页面 */
        nBegin++;
    }
    return lpRet; /* 分配的虚拟页面地址 */
}