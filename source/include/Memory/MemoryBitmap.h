#pragma once
#include "SimpleDef.h"

/* 物理内存页以 4 KiB 为单位进行分配 */
typedef struct
{
    DWORD dwPhysicalPagesCnt; // 物理页总数
    LPBYTE lpBitmap; // 位图地址
} MemoryBitmap, *LPMemoryBitmap;

void InitializeMemBitmap(LPMemoryBitmap lpMemBitmap);
BOOL QueryMemoryBitmap(LPMemoryBitmap lpMemBitmap, DWORD dwIndexOfByte);
void SetMemoryBitmap(LPMemoryBitmap lpMemBitmap, DWORD dwIndexOfByte);
