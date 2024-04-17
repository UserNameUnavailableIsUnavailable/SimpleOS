#include <Memory/PrimitiveMemoryManagement.h>
#include <Memory/AdvancedMemoryManagement.h>
#include <Utility/string.h>

/*
@brief 为内核分配虚拟页面
@param ncPages 需要的虚拟页面数量
@param dwAttributeBits 虚拟页面属性位
@param lpSave 起始虚拟地址保存到此处
@return 状态码
@note PTE 第 9 位置为 1，P 位置 0
*/
DWORD __cdecl AllocatePageForKernel(int ncPages, DWORD dwAttrbuteBits, LPVOID* lpSave)
{
    *lpSave = NULL; /* 分配的虚拟地址先置为 NULL */
    PageTableEntry* lpPageTableEntry = NULL; /* 页面 PTE 的地址 */
    /* 分页后，页表在逻辑上是连续的 */
    int nBegin = 256; /* 从实模式 1 MiB 映射的虚拟地址空间之后开始查找 */
    int nEnd = nBegin;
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
    if (!bSuccess)
    {
        return PAGE_ALLOCATE_CONTIGUOUS_PAGES_NOT_FOUND; /* 找不到连续虚拟页面 */
    }
    /* 找到连续的虚拟页面，预分配 */
    *lpSave = (LPVOID)GENERATE_VIRTUAL_ADDRESS(768 + nBegin / 1024, nBegin % 1024, 0); /* 由 PTE 序号得到 PTE 对应的虚拟地址 */
    while (nBegin < nEnd)
    {
        g_KernelPageTable[nBegin] |= PTE_ALLOCATED | dwAttrbuteBits; /* 分配虚拟页面 */
        nBegin++;
    }
    return PAGE_ALLOCATE_SUCCESS;
}