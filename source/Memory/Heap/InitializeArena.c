#include <Memory/Heap.h>
#include <Memory/Paging.h>

/*
@brief 初始化 Arena 描述符及 Arena
@param lpArenaDescriptor 指向 Arena 描述符的指针
@param wUnit Arena 分配单元的大小
@param lpArena 指向 Arena 的指针
@return 状态码
*/
DWORD InitializeArena(LPArenaDescriptor lpArenaDescriptor, WORD wUnit, LPVOID lpArena)
{
    LPDWORD lpBitmap = lpArena; /* Small Arena 位图指针 */
    lpArenaDescriptor->lpArena = lpArena; /* 描述符中保存的指向 Arena 的指针也要设置 */
    switch (wUnit)
    {
    case 16:
        lpArenaDescriptor->wszUnit = 16;
        lpArenaDescriptor->wcAvailable = (PAGE_SIZE - MAX(ARENA16_BITMAP_SIZE, 16)) / 16;
        lpBitmap[0] = 0xFFFFFFFC;
        for (int i = 1; i < ARENA16_BITMAP_SIZE / sizeof(DWORD); i++)
            lpBitmap[i] = 0xFFFFFFFF;
        break;
    case 32:
        lpArenaDescriptor->wszUnit = 32;
        lpArenaDescriptor->wcAvailable = (PAGE_SIZE - MAX(ARENA32_BITMAP_SIZE, 32)) / 32;
        lpBitmap[0] = 0xFFFFFFFE;
        for (int i = 1; i < ARENA32_BITMAP_SIZE / sizeof(DWORD); i++)
            lpBitmap[i] = 0xFFFFFFFF;
        break;
    case 64:
        lpArenaDescriptor->wszUnit = 64;
        lpArenaDescriptor->wcAvailable = (PAGE_SIZE - MAX(ARENA64_BITMAP_SIZE, 64)) / 64;
        lpBitmap[0] = 0xFFFFFFFE;
        lpBitmap[1] = 0xFFFFFFFF;
        break;
    case 128:
        lpArenaDescriptor->wszUnit = 128;
        lpArenaDescriptor->wcAvailable = (PAGE_SIZE - MAX(ARENA128_BITMAP_SIZE, 128)) / 128;
        lpBitmap[0] = 0xFFFFFFFE;
        break;
    case 256:
        lpArenaDescriptor->wszUnit = 256;
        lpArenaDescriptor->wcAvailable = (PAGE_SIZE - MAX(ARENA128_BITMAP_SIZE, 256)) / 256;
        lpArenaDescriptor->wcAvailable = 0xFFFF; /* 16 bits */
        break;
    /* 对于大页面，Arena 不必设置，位图即 wcAvailable */
    case 512:
        lpArenaDescriptor->wszUnit = 512;
        lpArenaDescriptor->wcAvailable = 0xFF; /* 8 bits */
        break;
    case 1024:
        lpArenaDescriptor->wszUnit = 1024;
        lpArenaDescriptor->wcAvailable = 0xF; /* 4 bits */
        break;
    case 2048:
        lpArenaDescriptor->wszUnit = 2048;
        lpArenaDescriptor->wcAvailable = 0x3; /* 2 bits */
        break;
    case 4096:
        lpArenaDescriptor->wszUnit = 4096;
        lpArenaDescriptor->wcAvailable = 0x1; /* 1 bit */
        break;
    default:
        return HEAP_INITIALIZE_INVALID_PARAM;
    }
    return HEAP_INITIALIZE_SUCCESS;
}