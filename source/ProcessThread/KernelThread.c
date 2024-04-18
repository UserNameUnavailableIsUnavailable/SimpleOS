#include <ProcessThread/ProcessThread.h>
LPThreadControlBlock CreateKernelThread(
    DWORD dwStackSize,
    LPTHREAD_START_ROUTINE lpStartAddress,
    LPVOID lpParameter,
    DWORD dwCreationFlags,
    LPVOID lpThreadId
)
{
    /* 默认大小为 1 页；若指定大小，则扩展为页大小的整数倍 */
    dwStackSize = dwStackSize == 0 ? 4096 : ((dwStackSize - 1) / 4096 + 1) * 4096;
    
}