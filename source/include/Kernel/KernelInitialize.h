#include <SimpleDef.h>
#include <IO/VideoTextMode.h>
#include <IntExcept/IntExcept.h>
#include <IntExcept/Debug.h>
#include <Memory/Paging.h>
#include <Memory/Heap.h>
#include <Utility/string.h>

/*
@brief 初始化内核及所有数据结构
*/
static void KernelInitialize()
{
    /* 如果开启优化，则允许使用 x86 指令集扩展 */
    VideoTextModeClearScreen();
    VideoTextModePutString("[INFO] Welcome to SimpleOS world! Start initializing the KERNEL.\r\n", VIDEO_TEXT_MODE_COLOR_INFO);
    InstallIDT(); /* 初始化中断硬件 */
    QueryMemoryInfo(g_MemoryAddressMap); /* 获取可用内存信息 */
    CreatePrimitiveMemoryPool(g_MemoryAddressMap); /* 创建原始内存池 */
    InitializeHeapForKernel(); /* 在内存池的基础上构建内核堆 */
}