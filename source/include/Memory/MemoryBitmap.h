#pragma once
#include "SimpleDef.h"

#define ARD_RAM (0)

typedef struct
{
    DWORD dwBaseAddrLow; // 低 32 位地址
    DWORD dwBaseAddrHigh; // 高 32 位地址（x64）
    DWORD dwLengthLow; // 低 32 位长度
    DWORD dwLengthHigh; // 高 32 位长度（x64）
    DWORD dwType; // 值为 0 表示可用，否则不可用
} AddressRangeDescriptor;

/* 物理内存页以 4 KiB 为单位进行分配 */
typedef struct
{
    DWORD dwPhysicalPagesCnt; // 物理页总数
    LPBYTE lpBitmap; // 位图地址
} MemoryBitmap, *LPMemoryBitmap;

void InitializeMemBitmap(LPMemoryBitmap lpMemBitmap);
BOOL QueryMemoryBitmap(LPMemoryBitmap lpMemBitmap, DWORD dwIndexOfByte);
void SetMemoryBitmap(LPMemoryBitmap lpMemBitmap, DWORD dwIndexOfByte);
