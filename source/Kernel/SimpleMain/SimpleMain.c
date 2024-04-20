#include <IO/VideoTextMode.h>
#include <IntExcept/IntExcept.h>
#include <IntExcept/Debug.h>
#include <Memory/Paging.h>
#include <Memory/Heap.h>
#include <Utility/string.h>
#include <Kernel/KernelInitialize.h>
int SimpleMain(void)
{
    KernelInitialize(); /* 初始化内核 */
    LPBYTE lpByte1 = KernelHeapAllocate(g_lpKernelHeap, 0, 16);
    LPBYTE lpByte2 = KernelHeapAllocate(g_lpKernelHeap, 0, 257);
    LPBYTE lpByte3 = KernelHeapAllocate(g_lpKernelHeap, 0, 16);
    LPBYTE lpByte4 = KernelHeapAllocate(g_lpKernelHeap, 0, 16);
    LPBYTE lpByte5 = KernelHeapAllocate(g_lpKernelHeap, 0, 8192);
    KernelHeapFree(g_lpKernelHeap, lpByte1);
    KernelHeapFree(g_lpKernelHeap, lpByte2);
    KernelHeapFree(g_lpKernelHeap, lpByte3);
    KernelHeapFree(g_lpKernelHeap, lpByte4);
    KernelHeapFree(g_lpKernelHeap, lpByte5);
    /* DWORD dwStatus = AllocateFrame((DWORD_PTR)lpPage, PTE_WRITEABLE); */
    // memcpy(lpPage, "Hello, world!", strlen("Hello, world!"));
    // memcpy(lpPage + 4096 * 99, "Second Page", strlen("Second Page"));
    // VideoTextModePrintFormatted("[OK] New page allocated 0x%x.\r\n", VIDEO_TEXT_MODE_COLOR_OK, (DWORD)lpPage);
    // VideoTextModePrintFormatted("[INFO] Writes \"%s\" to new page.\r\n", VIDEO_TEXT_MODE_COLOR_INFO, lpPage);
    /* DWORD dwBitOffset; */
    /* for (int i = 0; i < 514; i++) */
    /* { */
    /* dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_bmPrimitiveMemoryPool); */
    /* g_dwMemoryPoolBitmapSearchIndex = (dwBitOffset + 32) / 32; */
    /* if (dwBitOffset != INVALID_OFFSET) */
    /* { */
    /* VideoTextModePrintFormatted("bit offset = %d, index = %u\r\n", VIDEO_TEXT_MODE_COLOR_OK, dwBitOffset, g_dwMemoryPoolBitmapSearchIndex); */
    /* } */
    /* else */
    /* { */
    /* VideoTextModePrintFormatted("bit offset = %d, index = %u\r\n", VIDEO_TEXT_MODE_COLOR_ERR, dwBitOffset, g_dwMemoryPoolBitmapSearchIndex); */
    /* } */
    /* } */
    /* DWORD dwDwordOffset; */
    /* dwDwordOffset = ReleaseOccupiedBit(500, g_bmPrimitiveMemoryPool); */
    /* g_dwMemoryPoolBitmapSearchIndex = MAX(dwDwordOffset + 1, g_dwMemoryPoolBitmapSearchIndex); */
    /* dwDwordOffset = ReleaseOccupiedBit(510, g_bmPrimitiveMemoryPool); */
    /* g_dwMemoryPoolBitmapSearchIndex = MAX(dwDwordOffset + 1, g_dwMemoryPoolBitmapSearchIndex); */
    /* dwDwordOffset = ReleaseOccupiedBit(400, g_bmPrimitiveMemoryPool); */
    /* g_dwMemoryPoolBitmapSearchIndex = MAX(dwDwordOffset + 1, g_dwMemoryPoolBitmapSearchIndex); */
    /* dwBitOffset = AquireAvailableBit(g_dwMemoryPoolBitmapSearchIndex, g_bmPrimitiveMemoryPool); // 尝试分配 */
    /* if (dwBitOffset != INVALID_OFFSET) */
    /* { */
    /* VideoTextModePrintFormatted("bit offset = %d, index = %u\r\n", VIDEO_TEXT_MODE_COLOR_OK, dwBitOffset, g_dwMemoryPoolBitmapSearchIndex); */
    /* } */
    /* else */
    /* { */
    /* VideoTextModePrintFormatted("bit offset = %d, index = %u\r\n", VIDEO_TEXT_MODE_COLOR_ERR, dwBitOffset, g_dwMemoryPoolBitmapSearchIndex); */
    /* } */
    /* __asm sti */
    /* VideoTextModeClearScreen(); */
    /* KERNEL_ASSERT(0 == 1) */
    while (TRUE)
    {
        __asm hlt
    }
}