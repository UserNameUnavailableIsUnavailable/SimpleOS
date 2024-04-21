/*
操作系统中使用的全局数据结构，在编译链接时就确定
*/

#include <Memory/Primitive.h>
#include <Memory/Paging.h>
#include <Memory/Segmentation.h>
#include <Memory/Heap.h>
#include <ProcessThread/ProcessThread.h>
#include <IntExcept/IntExcept.h>

IntGateDescriptor g_IDT[256]; /* 中断描述符表 */
GlobalDescriptor g_GDT[256]; /* 全局描述符表（在内核中重新加载） */
DWORD_PTR g_dwlpPrimitiveMemoryPool = 0; /* 物理内存池的物理基址，类型有意设置为 DWORD_PTR 而非 LPVOID */
DWORD g_bmPrimitiveMemoryPool[PRIMITIVE_MEMORY_BITMAP_SIZE] = { 0 }; /* 原始内存池的位图 */
DWORD g_dwMemoryPoolBitmapSearchIndex = PRIMITIVE_MEMORY_BITMAP_SIZE; /* 用于加快查找速度的索引 */
PageTableInfo g_PageTableInfo[1024]; /* 记录每张页表中使用的表项数量，负数表示页表无效 */
LPArenaDescriptorTable g_lpKernelHeap; /* 内核堆 */
LPThreadControlBlock g_lpThreadQueue; /* 保存在内核中的线程控制块指针，指向创建的线程控制块 */