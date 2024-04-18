#include <Memory/Heap.h>
#include <Memory/Paging.h>
#include <Utility/string.h>

LPArenaDescriptorTable g_lpKernelHeap; /* 内核堆 */

DWORD InitializeHeapForKernel()
{
    AllocatePageForKernel(1, PTE_WRITEABLE, (LPVOID)&g_lpKernelHeap);
    memset(g_lpKernelHeap, 0, PAGE_SIZE); /* 第一页作为 Arena Descriptor Table，清空 */
    LPVOID lpArena;
    /* 16 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[0], 16, (LPVOID)lpArena);
    /* 32 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[1], 32, (LPVOID)lpArena);
    /* 64 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[2], 64, (LPVOID)lpArena);
    /* 128 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[3], 128, (LPVOID)lpArena);
    /* 256 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[4], 256, (LPVOID)lpArena);
    /* 512 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[5], 512, (LPVOID)lpArena);
    /* 1024 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[6], 1024, (LPVOID)lpArena);
    /* 2048 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[7], 2048, (LPVOID)lpArena);
    /* 4096 B Unit Arena */
    AllocatePageForKernel(1, PTE_WRITEABLE, &lpArena);
    InitializeArena(&g_lpKernelHeap[7], 4096, (LPVOID)lpArena);
    return 0;
}