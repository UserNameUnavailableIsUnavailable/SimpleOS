#include <Kernel/GlobalData.h>
#include <Memory/Heap.h>
#include <Utility/CLib.h>
#include <ProcessThread/ProcessThread.h>
#include <Utility/intrinsic.h>

static inline void AddPCBToTree(LPProcessControlBlock lpParent, LPProcessControlBlock lpChild)
{
    lpChild->lpSiblingProcess = lpParent->lpChildProcess; /* 子进程主动链接其兄弟 */
    lpParent->lpChildProcess = lpChild; /* 父进程链接到新的子进程，由子进程逐个找到其兄弟 */
}

LPProcessControlBlock CreateProcess
(
    LPCSTR lpApplicationName,
    LPCSTR lpCommandLine,
    DWORD dwCreationFlags,
    LPVOID lpEnvironment
)
{
    LPProcessControlBlock lpNewProcess = HeapAllocate(g_lpKernelHeap, HEAP_ZERO_MEMORY, sizeof(ProcessControlBlock)); /* 创建 PCB */
    /* 获取当前线程 */
    /* 创建进程属于操作系统功能，因此必然在内核态完成 */
    /* 通过当前栈的栈底可访问到 TCB */
    LPThreadControlBlock lpCurrentThread = (LPVOID)((DWORD)(&lpCurrentThread) & 0xFFFFE000);
    AddPCBToTree(lpCurrentThread->lpProcess, lpNewProcess); /* 新创建的进程成为当前进程的子进程 */
    /* 为新进程创建新的页目录 */
    LPPageDirectoryEntry lpPageDirectory;
    AllocatePageForKernel(1, PDE_WRITEABLE, (LPVOID)&lpPageDirectory); /* 为用户进程分配页目录 */
    /* 初始化页目录 */
    memset(lpPageDirectory, 0, PAGE_SIZE);
    for (DWORD i = 768; i < 1023; i++)
    {
        lpPageDirectory[i] = g_MasterPageTable[1023][i]; /* 768 ~ 1022 内核页目录全部复制 */
    }
    DWORD dwPageTableIndex = RESOLVE_PDE_INDEX(lpPageDirectory); /* 新创建的页目录在主控页目录中的 PDE 索引，即页表号 */
    DWORD dwPageIndex = RESOLVE_PTE_INDEX(lpPageDirectory); /* 映射的页表项索引 */
    DWORD dwCR3 = g_MasterPageTable[dwPageTableIndex][dwPageIndex] & 0xFFFFF000;
    lpNewProcess->lpVirtualPageDirectory = lpPageDirectory; /* 在内核中对该页目录的映射 */
    lpNewProcess->dwCR3 = dwCR3; /* 物理页框号 */
    /* 为新进程创建主线程 */
    LPThreadControlBlock lpMainThread = HeapAllocate(g_lpKernelHeap, HEAP_ZERO_MEMORY, PAGE_SIZE * 2); /* 主线程内核堆 */
    /* 在内核堆中创建 PCB 时已经全部清零，因此只需要将需要的字段设置相应的值 */
    lpMainThread->lpKernelStack = (LPVOID)((DWORD)lpMainThread + PAGE_SIZE * 2); /* 主线程的内核栈顶 */
    lpMainThread->bIsIdle = FALSE;
    lpMainThread->dwPriority = 10;
    lpMainThread->nTicks = 10;
    lpMainThread->dwStatus = THREAD_READY;
    lpMainThread->context.dwCS = SELECTOR_KERNEL_CODE;
    lpMainThread->context.dwDS = SELECTOR_KERNEL_DATA;
}