/*
操作系统中使用的全局数据结构，在编译链接时就确定
*/

#include <Kernel/GlobalData.h>

DWORD_PTR g_dwlpPrimitiveMemoryPool = 0;
DWORD g_bmPrimitiveMemoryPool[PRIMITIVE_MEMORY_BITMAP_SIZE] = {0};
DWORD g_dwMemoryPoolBitmapSearchIndex = PRIMITIVE_MEMORY_BITMAP_SIZE;
LPArenaDescriptorTable g_lpKernelHeap;
#include <Memory/Segmentation.h>
TaskStateSegment g_TaskstateSegment = {
    .dwRing0StaskSegment = SELECTOR_KERNEL_DATA,
    .wIOMapBaseAddress = sizeof(TaskStateSegment)
};