#pragma once

#include <SimpleDef.h>

#define PAGE_SIZE (0x1000)
#define PAGE_DIRECTORY_SIZE (0x1000)
#define PAGE_TABLE_SIZE (0x1000)

// 页目录项
#define PDE_PRESENT (1)
#define PDE_WRITEABLE (1 << 1)
#define PDE_USER (1 << 2)
#define PDE_PAGE_LEVEL_WRITE_THROUGH (1 << 3)
#define PDE_PAGE_LEVEL_CACHE_DISABLE (1 << 4)
#define PDE_ACCESSED (1 << 5)
// 脏位，只在用做 4 MiB 页表索引时有效
#define PDE_DIRTY (1 << 6)
//// PS 位 clear： 指向页表；set： 指向 4 MiB 的页面
#define PDE_PAGE_SIZE (1 << 7)
#define PDE_GLOBAL (1 << 8)
#define PDE_ALLOCATED (1 << 9)

// 页表项
#define PTE_PRESENT (1)
#define PTE_WRITEABLE (1 << 1)
#define PTE_USER (1 << 2)
#define PTE_PAGE_LEVEL_WRITE_THROUGH (1 << 3)
#define PTE_PAGE_LEVEL_CACHE_DISABLE (1 << 4)
#define PTE_ACCESSED (1 << 5)
#define PTE_DIRTY (1 << 6)
#define PTE_PAGE_ATTRIBUTE_TABLE (1 << 7)
#define PTE_GLOBAL (1 << 8)
#define PTE_ALLOCATED (1 << 9)


typedef DWORD PageDirectoryEntry;

typedef DWORD PageTableEntry;

typedef WORD VideoTextModeChar;

typedef struct __AddressRangeDescriptor
{
    DWORD_PTR dwlpBaseAddrLow; // 低 32 位地址
    DWORD_PTR dwlpBaseAddrHigh; // 高 32 位地址（x64）
    DWORD dwLengthLow; // 低 32 位长度
    DWORD dwLengthHigh; // 高 32 位长度（x64）
    DWORD dwType; // 值为 0 表示可用，否则不可用
    DWORD dwExtendedAttributes; // 扩展属性字段
} AddressRangeDescriptor, *LPAddressRangeDescriptor, *LPMemoryAddressMap;

typedef struct __PageTableInfo
{
    short sFirstAvailableEntry; // 页表中自前向后第一条可用 PTE 的索引（序号）
    short scPageTableEntriesInUse; // 页表中的页表项数量
} PageTableInfo, *LPPageTableInfo;


/* 解析虚拟地址中的页目录索引 */
#define RESOLVE_PDE_INDEX(VIRTUAL_ADDRESS) ((VIRTUAL_ADDRESS & 0xFFC00000) >> 22)
/* 解析虚拟地址中的页表索引 */
#define RESOLVE_PTE_INDEX(VIRTUAL_ADDRESS) ((VIRTUAL_ADDRESS & 0x3FF000) >> 12)
/* 解析虚拟地址中的页内偏移 */
#define RESOLVE_INPAGE_OFFSET(VIRTUAL_ADDRESS) ((VIRTUAL_ADDRESS & 0xFFF))
/* 由页目录索引、页表索引、页内偏移计算虚拟地址 */
#define GENERATE_VIRTUAL_ADDRESS(PDE_INDEX, PTE_INDEX, INPAGE_OFFSET) ((PDE_INDEX << 22) + (PTE_INDEX << 12) + (INPAGE_OFFSET))
/* 内核虚拟空间起始地址 IVT、BootLoader（可覆盖） */
#define KERNEL_SPACE_BASE GENERATE_VIRTUAL_ADDRESS(768, 0, 0)

/* 内核虚拟映像基址 */
#define KERNEL_IMAGE_BASE (0xC0065000)

/* BootLoader 为内核准备的数据结构，外部链接 */
#define KERNEL_VIDEO_COLOR_SIZE (0x10000) // 彩色显存大小
#define KERNEL_VIDEO_BLKWHT_SIZE (0x8000) // 黑白显存大小
#define KERNEL_VIDEO_TEXT_MODE_SIZE (0x8000) // 8025 文本大小
extern WORD g_VideoTextModeMemory[KERNEL_VIDEO_TEXT_MODE_SIZE / sizeof(WORD)]; // 8025 显存
extern WORD g_VideoColorMemory[KERNEL_VIDEO_COLOR_SIZE / sizeof(WORD)]; // 彩色显存
extern WORD g_VideoBlackWhiteMemory[KERNEL_VIDEO_BLKWHT_SIZE / sizeof(WORD)]; // 黑白显存
extern AddressRangeDescriptor g_MemoryAddressMap[64]; // 内存地址图
extern PageDirectoryEntry g_PageDirectory[1024]; // 页目录
extern PageTableEntry g_PageTable768[1024]; // 768 号页表

/* 内存管理错误状态码 */
#define PRIMITIVE_MEMORY_BITMAP_SIZE (2 * (2 << 20) / (2<< 12) / (sizeof(DWORD) * 8))
#define MEMORY_BITMAP_INVALID_OFFSET (0xFFFFFFFF)
#define MEMORY_ALLOCATE_SUCCESS (0)
#define MEMORY_ALLOCATE_PAGE_TABLE_NOT_PRESENT (1)
#define MEMORY_ALLOCATE_PTE_IN_USE (2)
#define MEMORY_ALLOCATE_PTE_UNALLOCATED (3)
#define MEMORY_ALLOCATE_PHYSICAL_MEMORY_INSUFFICIENT (4)

extern LPVOID g_lpPrimitiveMemoryPool; // 物理内存池起始物理地址
extern DWORD g_bmPrimitiveMemoryPool[PRIMITIVE_MEMORY_BITMAP_SIZE]; // 记录 2 MiB 原始内存池分配情况，1 表示对应页面可用
extern DWORD g_dwMemoryPoolBitmapSearchIndex; // 内存池位图查询索引
extern PageTableInfo g_PageTableInfo[1024]; // 1024 张页表的信息

