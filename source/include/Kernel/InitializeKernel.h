#pragma once
#include <SimpleDef.h>
#include <IO/VideoTextMode.h>
#include <IntExcept/IntExcept.h>
#include <IntExcept/Debug.h>
#include <Memory/Paging.h>
#include <Memory/Heap.h>
#include <Memory/Segmentation.h>
#include <Utility/string.h>
#include <Utility/intrinsic.h>
#include <IntExcept/InteruptHardware.h>

extern void (*g_aIntExceptEntrypoint[33])(void); /* 中断入口函数 */
extern IntGateDescriptor g_IDT[256]; /* 中断描述符表*/
extern GlobalDescriptor g_GDT[256]; /* 全局描述符表（在内核中重新加载） */

static void InitializeHeapForKernel(void);
static inline void __cdecl InitializeInteruptHardware(void);
static void InitializeInteruptDescriptorTable(void);
static void InitializePrimitiveMemoryPool(void);
/*
@brief 初始化内核及所有数据结构
*/
static void KernelInitialize()
{
    /* 如果开启优化，则允许使用 x86 指令集扩展 */
    VideoTextModePutString("[INFO] Welcome to SimpleOS world! Start initializing the KERNEL.\r\n", VIDEO_TEXT_MODE_COLOR_INFO);
    InitializeInteruptDescriptorTable(); /* 初始化 IDT */
    QueryMemoryInfo(); /* 获取可用内存信息 */
    InitializePrimitiveMemoryPool(); /* 创建原始内存池 */
    InitializeHeapForKernel(); /* 在内存池的基础上构建内核堆 */
}

/* 
@brief 初始化中断硬件
*/
static inline void __cdecl InitializeInteruptHardware(void)
{
/* 8259A 可编程中断芯片初始化 */
#ifdef _8259A_
    /* 初始化主片 */
    __outbyte(PIC_MASTER_CTRL_PORT, 0x11);
    __outbyte(PIC_MASTER_DATA_PORT, 0x20); /* 0x20 ~ 0x27 */
    __outbyte(PIC_MASTER_DATA_PORT, 0x04); /* IRQ2 接 slave */
    __outbyte(PIC_MASTER_DATA_PORT, 0x01); /* EOI */
    /* 初始化从片 */
    __outbyte(PIC_SLAVE_CTRL_PORT, 0x11);
    __outbyte(PIC_SLAVE_DATA_PORT, 0x28);
    __outbyte(PIC_SLAVE_DATA_PORT, 0x02); /* 连接到主片的 IRQ2 */
    __outbyte(PIC_SLAVE_DATA_PORT, 0x01); /* EOI */

    __outbyte(PIC_MASTER_DATA_PORT, 0xFE); /* 打开时钟中断 */
    __outbyte(PIC_SLAVE_DATA_PORT, 0xFF);
#endif
/* 8253 计数器初始化 */
#ifdef _8253_
    __outbyte(PIT_CONTROL_WORD_PORT, PIT_COUNTER0_SELECTOR | PIT_COUNTER0_RW_MODE | PIT_COUNTER0_MODE);
    __outbyte(PIT_COUNTER0_PORT, (BYTE)PIT_COUNTER0_INIT_VALUE); /* 低 8 位 */
    __outbyte(PIT_COUNTER0_PORT, (BYTE)(PIT_COUNTER0_INIT_VALUE) >> 8); /* 高 8 位 */
#endif
    VideoTextModePutString("[OK] Successfully initialize interupt hardware.\r\n", VIDEO_TEXT_MODE_COLOR_OK);
}

/*
@brief 初始化内核堆
*/
static void InitializeHeapForKernel(void)
{
    KERNEL_ASSERT(PAGE_ALLOCATE_SUCCESS == AllocatePageForKernel(1, PTE_WRITEABLE, (LPVOID)&g_lpKernelHeap));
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
}

/*
@brief 初始化 IDT
*/
static void InitializeInteruptDescriptorTable(void)
{
    for (int i = 0; i < sizeof(g_aIntExceptEntrypoint) / sizeof(IntGateDescriptor); i++)
    {
        g_IDT[i] = MAKE_INT_GATE_DESCRIPTOR((DWORD_PTR)g_aIntExceptEntrypoint[i], SEGMENT_CODE, INT_GATE_SUPERVISOR, INT_GATE_PRESENT);
    }
    QWORD qwIDTR = (QWORD)((256 << 3)  - 1) | ((QWORD)(g_IDT) << 16); /* 注意小端方式，IDTR 本身占 48 B，因此只能用 QWORD 存放 */;
    __lidt(&qwIDTR); /* 加载 IDT */
}

/*
@brief 开辟原始内存池
@return 内存池中包含的页面数量
@note 开辟大小为 2 MiB 的原始内存池（必须为连续的物理内存块），返回值即原始内存池实际包含的页面数（512 个页面）
*/
void InitializePrimitiveMemoryPool(void)
{
    LPAddressRangeDescriptor lpARDS = g_MemoryAddressMap;
    while (lpARDS->dwType != 0) 
    {
        if (lpARDS->dwType == 1 && lpARDS->dwlpBaseAddrLow >= 0x100000 && lpARDS->dwLengthLow >= 16 * 1024 * 1024) /* 找到实模式 1MiB 以外的第一块可用的 2 MiB 连续物理内存 */
        {
            g_dwlpPrimitiveMemoryPool = (lpARDS->dwlpBaseAddrLow); /* 内存池基址 */
            break;
        }     
        lpARDS++;
    }
    /* 内存池必须正确初始化，且内存池基址非 NULL */
    KERNEL_ASSERT(g_dwlpPrimitiveMemoryPool != 0);
    /* 物理内存池位图初始化，全部置为 1 表示可用 */
    memset(g_bmPrimitiveMemoryPool, 0xFF, sizeof(g_bmPrimitiveMemoryPool));
    /* BootLoader 中曾将页目录 0 号 PDE 指向 768 号页表，进入内核后需要清除 */
    g_PageDirectory[0] = 0;
    /* 配置页表信息结构体，记录每个页表此时的状态 */
    memset(g_PageTableInfo, 0xFF, 768 * sizeof(PageTableInfo)); /* 0 ~ 767 页表未使用，查询索引及页表使用中 PTE 数量设置为负数 */
    memset(g_PageTableInfo + 769, 0xFF, 254 * sizeof(PageTableInfo)); /* 769 ~ 1022 页表未使用，查询索引及使用中 PTE 数量设为负数 */
    /* 768 号页表中 0 ~ 255 PTE 倍占用，用于映射实模式 1 MiB 内存空间 */
    g_PageTableInfo[768].sFirstAvailableEntry = 256; /* 768 号页表已经占用 0 ~ 255 号 PTE */
    g_PageTableInfo[768].scPageTableEntriesInUse = 256; /* 768 号页表 256 ~ 1023 号 PTE 可用 */
    VideoTextModePutString("[OK] Successfully initializes primitive memory pool.\r\n", VIDEO_TEXT_MODE_COLOR_OK);
}