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
    g_lpKernelHeap[0].wszUnit=16;
    InitializeKernelArena(&g_lpKernelHeap[0]);
    /* 32 B Unit Arena */
    g_lpKernelHeap[1].wszUnit=32;
    InitializeKernelArena(&g_lpKernelHeap[0]);
    /* 64 B Unit Arena */
    g_lpKernelHeap[2].wszUnit=64;
    InitializeKernelArena(&g_lpKernelHeap[0]);
    /* 128 B Unit Arena */
    g_lpKernelHeap[3].wszUnit=128;
    InitializeKernelArena(&g_lpKernelHeap[0]);
    /* 256 B Unit Arena */
    g_lpKernelHeap[4].wszUnit=256;
    InitializeKernelArena(&g_lpKernelHeap[0]);
    /* 512 B Unit Arena */
    g_lpKernelHeap[5].wszUnit=512;
    InitializeKernelArena(&g_lpKernelHeap[0]);
    /* 1024 B Unit Arena */
    g_lpKernelHeap[6].wszUnit=1024;
    InitializeKernelArena(&g_lpKernelHeap[0]);
    /* 2048 B Unit Arena */
    g_lpKernelHeap[7].wszUnit=2048;
    InitializeKernelArena(&g_lpKernelHeap[0]);
    return 0;
}