#pragma once
#include <SimpleDef.h>
#include <Memory/AddressRangeDescriptor.h>
#define PRIMITIVE_MEMORY_BITMAP_SIZE (2 * (2 << 20) / (2<< 12) / (sizeof(DWORD) * 8))
#define PRIMITIVE_MEMORY_BITMAP_INVALID_OFFSET (0xFFFFFFFF)
#define KERNEL_PAGE_ALLOCATE_FAIL (0xFFFFFFFF)
#define KERNEL_PAGE_ALLOCATE_SUCCESS (0)
extern DWORD_PTR g_dwPrimitiveMemoryPoolBase;
extern volatile DWORD g_dwaPrimitiveMemoryPoolBitmap[PRIMITIVE_MEMORY_BITMAP_SIZE]; // 记录 2 MiB 原始内存池分配情况，1 表示对应页面可用
extern volatile DWORD g_dwMemoryPoolBitmapSearchIndex;

void QueryMemoryInfo(LPMemoryAddressMap lpMemoryAddressMap);
void CreatePrimitiveMemoryPool(LPMemoryAddressMap lpMemoryAddressMap);
__declspec(naked) extern DWORD __fastcall AquireAvailableBit(DWORD cdBitmap, volatile DWORD dwaBitmap[]);
__declspec(naked) extern DWORD __fastcall ReleaseOccupiedBit(DWORD nBitOffset, volatile DWORD dwaBitmap[]);
DWORD __cdecl KernelPageAllocate(DWORD_PTR dwVirtualAddress, DWORD dwControlBits);