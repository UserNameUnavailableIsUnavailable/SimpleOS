#pragma once
#include <SimpleDef.h>
#include <Memory/Paging.h>

void QueryMemoryInfo(LPMemoryAddressMap lpMemoryAddressMap);

void CreatePrimitiveMemoryPool(LPMemoryAddressMap lpMemoryAddressMap);

/*
@brief 自后向前搜索位图，获取位图中可用的一位，并将该位清空
@param cdBitmap 位图的大小（以 DWORD 为单位）
@param dwaBitmap 位图数组
@return 可用的位在位图中的相对于位图起始处偏移量（以位为单位）
*/
__declspec(naked) extern DWORD __fastcall AquireAvailableBit(DWORD cdBitmap, DWORD dwaBitmap[]);

/*
@brief 释放位图中被占用的位，将对应位置位
@param nBitOffset 释放的位在位图中的偏移（以位为单位）
@param dwaBitmap 位图数组
@return 若释放的位已经置位（说明未分配），则返回 PRIMITIVE_MEMORY_BITMAP_INVALID_OFFSET；
        否则，返回被释放的位在位图 DWORD 数组中的索引，即被释放的位在哪个 DWORD 中。
*/
__declspec(naked) extern DWORD __fastcall ReleaseOccupiedBit(DWORD nBitOffset, DWORD dwaBitmap[]);
