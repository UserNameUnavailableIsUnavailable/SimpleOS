#pragma once
#include <SimpleDef.h>

/*
@brief Arena 描述符，每个 Arena 严格对应于一张虚拟页
@note 只有 wszUnit 为大于等于 16 且为 2 的整数次幂时，才表示指向有效的 Arena。
wszUnit 还可取 ARENA_NONE 和 ARENA_MORE，分别代表不指向任何内容以及指向另一张描述符表。
*/
typedef struct __ArenaDescriptor
{
    WORD wszUnit; /* 基本分配单元大小，必须大于等于 16 且为 2 的整数次幂 */
    WORD wcAvailable; /* 对于 Small Arena，指示 Arena 中可用的单元数量；对于 Big Arena，此项存放位图 */
    LPVOID lpArena; /* 指向 Arena 的指针 */
} ArenaDescriptor, *LPArenaDescriptor, *LPArenaDescriptorTable;

#define ARENA_NONE (0) /* wszUnit 为此值表示当前描述符不指向任何内容 */
#define ARENA_MORE (1) /* wszUnit 为此值表示当前描述符指向描述符表 */

/* 128 B 及以下属于 Small Arena，位图至少占用一个单元，下面列举的是位图实际大小 */
#define ARENA16_BITMAP_SIZE (32) /* 刚好需要 32 B 位图 */
#define ARENA32_BITMAP_SIZE (16) /* 16 B 位图 */
#define ARENA64_BITMAP_SIZE (8) /* 8 B 位图 */
#define ARENA128_BITMAP_SIZE (4) /* 4 B 位图 */
/* 256 B 及以上属于 Big Arena，位图恰好能够被 wcAvailable 容纳 */

#define HEAP_INITIALIZE_SUCCESS (0)
#define HEAP_INITIALIZE_INVALID_PARAM (1)

extern LPArenaDescriptorTable g_lpKernelHeap; /* 内核堆 */
DWORD InitializeArena(LPArenaDescriptor lpArenaDescriptor, WORD wUnit, LPVOID lpArena);
DWORD InitializeHeapForKernel();