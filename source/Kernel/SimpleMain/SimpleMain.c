#include <IO/VideoTextMode.h>
#include <IntExcept/IntExcept.h>
#include <IntExcept/Debug.h>
#include <Memory/Paging.h>
#include <Memory/Heap.h>
#include <Utility/string.h>
#include <Kernel/InitializeKernel.h>
int SimpleMain(void)
{
    KernelInitialize(); /* 初始化内核 */
    __asm sti
    while (TRUE)
    {
    }
}