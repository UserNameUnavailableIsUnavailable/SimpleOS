#pragma once
#include "SimpleDef.h"
#include "Memory/AddressRangeDescriptor.h"
#define PRIMITIVE_MEMORY_BITMAP_SIZE (2 * (2 << 20) / (2<< 12) / (sizeof(DWORD) * 8))

extern BOOL g_isPrimitiveMemoryPoolBitmapEnabled;
extern LPVOID g_lpPrimitiveMemoryPoolBase;
extern volatile DWORD g_dwaPrimitiveMemoryPoolBitmap[PRIMITIVE_MEMORY_BITMAP_SIZE]; // 记录 2 MiB 原始内存池分配情况，1 表示对应页面可用
extern volatile DWORD g_dwMemoryPoolBitmapSearchIndex;

void QueryMemoryInfo(LPMemoryAddressMap lpMemoryAddressMap);
void CreatePrimitiveMemoryPool(LPMemoryAddressMap lpMemoryAddressMap);
extern int __declspec(naked) PrimitivePageAllocate();