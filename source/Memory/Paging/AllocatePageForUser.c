#include <Memory/Paging.h>
#include <Utility/CLib.h>
#include <Kernel/GlobalData.h>
#include <IntExcept/Debug.h>

/*
@brief 为用户分配虚拟页面
@param `ncPages` 需要的虚拟页面数量
@param `dwAttributeBits` 虚拟页面属性位
@param `lpSave` 起始虚拟地址保存到此处
@return 状态码
@note PTE 第 9 位置为 1，P 位置 0
*/
DWORD __cdecl AllocatePageForUser(int ncPages, DWORD dwAttrbuteBits, LPVOID* lpSave)
{
    KERNEL_ASSERT((dwAttrbuteBits & PTE_USER) == PTE_USER); /* 权限必须为用户 */
    *lpSave = NULL; /* 分配的虚拟地址先置为 NULL */
    PageTableEntry* lpPageTableEntry = NULL; /* 页面 PTE 的地址 */
    /* 分页后，页表在逻辑上是连续的 */
    int nBegin = 1024; /* 页目录第一项不可使用，故从第 1024 项逻辑页表项开始搜索 */
    int nEnd = nBegin;
    BOOL bSuccess = FALSE;
    /* 遍历页表，此过程中若页表缺失，则会触发 #PF，由中断处理程序补充该页表的定义 */
    while (nBegin < 768 * 1024 && nEnd < 768 * 1024) /* 遍历用户空间的页表 */
    {
        if (nEnd - nBegin == ncPages)
        {
            bSuccess = TRUE;
            break; /* 找到了可连续分配的页面 */
        }
        else
        {
            if (0 == (g_SlavePageTable[nEnd / 1024][nEnd % 1024] & (PTE_PRESENT | PTE_ALLOCATED))) /* 页面可分配 */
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
    *lpSave = (LPVOID)GENERATE_VIRTUAL_ADDRESS(nBegin / 1024, nBegin % 1024, 0); /* 由 PTE 序号得到 PTE 对应的虚拟地址 */
    while (nBegin < nEnd)
    {
        g_SlavePageTable[nBegin / 1024][nBegin % 1024] |= PTE_ALLOCATED | PTE_USER | dwAttrbuteBits; /* 分配虚拟页面 */
        nBegin++;
    }
    return PAGE_ALLOCATE_SUCCESS;
}