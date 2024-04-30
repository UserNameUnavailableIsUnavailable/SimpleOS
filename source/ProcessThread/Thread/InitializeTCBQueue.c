#include <ProcessThread/ProcessThread.h>
#include <Memory/Heap.h>
#include <Kernel/GlobalData.h>
#include <Utility/intrinsic.h>
#include <IntExcept/Debug.h>


static inline void IdleProc(void)
{
    while (TRUE);
}

LPTCBQUEUE InitializeTCBQueue(void)
{
    LPTCBQUEUE lpQueue;
    lpQueue = (LPVOID)(0xFFFFE000 & (DWORD)&lpQueue); /* 在内核堆中分配两个页面用作线程的内核栈，线程的内核栈底存放 TCB */
    lpQueue->context.dwCS = SELECTOR_KERNEL_CODE;
    lpQueue->context.dwDS = SELECTOR_KERNEL_DATA;
    lpQueue->context.dwES = 0;
    lpQueue->context.dwFS = 0;
    lpQueue->context.dwGS = 0;
    lpQueue->context.dwSS = SELECTOR_KERNEL_DATA;
    lpQueue->context.dwEAX = 0;
    lpQueue->context.dwECX = 0;
    lpQueue->context.dwEDX = 0;
    lpQueue->context.dwEBX = 0;
    lpQueue->context.dwESI = 0;
    lpQueue->context.dwEDI = 0;
    lpQueue->lpKernelStack = (LPVOID)((DWORD)lpQueue + PAGE_SIZE * 2); /* 初始栈顶 */
    lpQueue->context.dwESP = (DWORD)lpQueue + PAGE_SIZE * 2; /* 初始栈顶 */
    lpQueue->context.dwEBP = (DWORD)lpQueue + PAGE_SIZE * 2; /* 初始栈顶 */
    lpQueue->context.dwEFLAGS = __readeflags();
    lpQueue->context.dwEIP = (DWORD_PTR)IdleProc;
    lpQueue->bIsIdle = TRUE; /* 创建一个 Idle 线程，也即双向链表的头结点 */
    lpQueue->dwPriority = 1;
    lpQueue->nTicks = 1;
    lpQueue->lpPrev = lpQueue;
    lpQueue->lpNext = lpQueue;
    lpQueue->lpStartAddress = IdleProc;
    lpQueue->lpParameter = NULL;
    lpQueue->lpSibling = NULL;
    lpQueue->dwPriority = 3;
    return lpQueue;
}