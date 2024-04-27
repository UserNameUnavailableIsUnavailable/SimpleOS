#include <ProcessThread/ProcessThread.h>
#include <IntExcept/IntExcept.h>
#include <Kernel/GlobalData.h>
#include <Utility/string.h>
#include <Utility/intrinsic.h>

void ScheduleThread(LPIntExceptContext lpIntExceptContext)
{
    LPThreadControlBlock lpTCB = (LPThreadControlBlock)((DWORD)(&lpTCB) & 0xFFFFE000); /* 当前处理器上的 TCB */
    
    /* 需要挂起的线程应加入相应的挂起队列 */
    if (lpTCB->dwStatus == THREAD_SUSPENDED)
    {

    }
    /* 时间片到 */
    else if (--lpTCB->nTicks == 0)
    {
        AppendTCBToQueue(g_lpReadyTCBQueue, lpTCB); /* 将正在运行的线程加入就绪队列 */
        lpTCB->dwStatus = THREAD_READY; /* 修改线程状态为就绪 */
    }
    else /* 不需挂起，时间片也未到 */
    {
        return; /* 不进行调度 */
    }
    memcpy(&lpTCB->context, lpIntExceptContext, sizeof(IntExceptContext)); /* 保存当前线程上下文到 thread A 的 TCB 中 */
    LPThreadControlBlock lpDispatch = FetchTCBFromQueue(g_lpReadyTCBQueue); /* 从就绪队列中取出下个等待执行的线程 thread B */
    /* 恢复线程 B 的运行环境 */
    DWORD dwKernelESP = (lpDispatch->context.dwCS & 0x11) == 0 ? 
    lpDispatch->context.dwESP : (DWORD_PTR)lpDispatch->lpKernelStack; /* 若 B 被中断时 CPL 为 0，即在内核态被中断，
    则保存在 TCB 中的 ESP 为中断前 B 线程内核栈顶指针 */
    dwKernelESP -= sizeof(IntExceptContext); /* 为构造中断现场预留空间 */
    memcpy((LPDWORD)(dwKernelESP), &lpDispatch->context, sizeof(IntExceptContext)); /* 在构造的中断栈中填充 thread B 线程上下文 */
    lpDispatch->nTicks = lpDispatch->dwPriority; /* 优先级即线程可运行的时间片 */
    lpDispatch->dwStatus = THREAD_RUNNING;
    /* 恢复 thread B 的页目录 */
    // if (__readcr3() != lpDispatch->lpProcess->dwCR3) /* 需要进行页表切换，页表切换回清空 TLB，效率起见先进行判断 */
        // __writecr3(lpDispatch->lpProcess->dwCR3); /* 由于内核空间在与主控页表同步，因此切换页表不影响对当前栈帧和代码段的访问 */
    WORD wTRIndex = __str() >> 3; /* 获取 TSS 段描述符在 GDT 中的位置 */
    QWORD qwGDTR;
    __sgdt(&qwGDTR);
    qwGDTR >>= 16; /* GDT 基址 */
    GlobalDescriptor* lpGDT = (LPVOID)qwGDTR;
    LPTaskStateSegment lpTSS = (LPTaskStateSegment)RESOLVE_BASE_FROM_DESCRIPTOR(*(lpGDT + 5)); /* 取出 TSS 地址 */
    lpTSS->dwRing0ESP = (DWORD)lpDispatch->lpKernelStack; /* 修改为 B 的栈顶 */
    RestoreThreadContext(dwKernelESP); /* 切换到 B 线程的内核栈帧，然后中断返回实现线程切换 */
}