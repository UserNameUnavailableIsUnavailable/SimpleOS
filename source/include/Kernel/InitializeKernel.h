#pragma once
#include <SimpleDef.h>
#include <Kernel/GlobalData.h>
#include <IO/VideoTextMode.h>
#include <IntExcept/IntExcept.h>
#include <IntExcept/Debug.h>
#include <Memory/Paging.h>
#include <Memory/Heap.h>
#include <Memory/Segmentation.h>
#include <Utility/string.h>
#include <Utility/intrinsic.h>
#include <IntExcept/InteruptHardware.h>
#include <ProcessThread/ProcessThread.h>
static void ReloadGlobalDescriptorTable(void);
static inline void InitializeInteruptHardware(void);
static void InitializeInteruptDescriptorTable(void);
static void InitializePrimitiveMemoryPool(void);
static void InitializeHeapForKernel(void);
void InitializeProcess(void);
/*
@brief 初始化内核及所有数据结构
*/
static void KernelInitialize()
{
    /* 如果开启优化，则允许使用 x86 指令集扩展 */
    VideoTextModePutString("[INFO] Welcome to SimpleOS! Start initializing the KERNEL.\r\n", VIDEO_TEXT_MODE_COLOR_INFO);
    ReloadGlobalDescriptorTable();
    InitializeInteruptHardware();
    InitializeInteruptDescriptorTable(); /* 初始化 IDT */
    QueryMemoryInfo(); /* 获取可用内存信息 */
    InitializePrimitiveMemoryPool(); /* 创建原始内存池 */
    InitializeHeapForKernel(); /* 在内存池的基础上构建内核堆 */
}

/*
@brief 重新加载 GDT
*/
static void ReloadGlobalDescriptorTable(void)
{
    memset(g_GDT, 0, sizeof(g_GDT)); /* 内核的 GDT 将覆盖 BIOS IVT 和部分 boot loader */
    /* 遵照引导加载器中的 GDT 布局方式，前两个分别为代码段和数据段，这样可以不变动 CS 和 DS 的值 */
    g_GDT[1] = MAKE_SEGMENT_DESCRIPTOR(0xFFFFF, 0, 0b1000, 1, 0, 1, 0, 0, 1, 1); /* Kernel Code Segment, execute only */
    g_GDT[2] = MAKE_SEGMENT_DESCRIPTOR(0xFFFFF, 0, 0b0010, 1, 0, 1, 0, 0, 1, 1); /* Kernel Data Segment, read/write */
    g_GDT[3] = MAKE_SEGMENT_DESCRIPTOR(0xBFFFF, 0, 0b1000, 1, 3, 1, 0, 0, 1, 1); /* User Code Segment, execute only */
    g_GDT[4] = MAKE_SEGMENT_DESCRIPTOR(0xBFFFF, 0, 0b0010, 1, 3, 1, 0, 0, 1, 1); /* User Data Segment, read/write */
    QWORD qwGDTR = ((sizeof(g_GDT) - 1) | ((QWORD)g_GDT << 16));
    /* 为提高效率，直接使用内联汇编 */
    __asm
    {
        lea eax, qwGDTR
        lgdt [eax]
    }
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
@brief 初始化 IDT
*/
static void InitializeInteruptDescriptorTable(void)
{
    memset(g_IDT, 0, sizeof(g_IDT));
    for (int i = 0; i < sizeof(g_aIntExceptEntrypoint) / sizeof(void(*)(void)); i++)
    {
        g_IDT[i] = MAKE_INT_GATE_DESCRIPTOR((DWORD_PTR)g_aIntExceptEntrypoint[i], SELECTOR_KERNEL_CODE, INT_GATE_SUPERVISOR, INT_GATE_PRESENT);
    }
    QWORD qwIDTR = (QWORD)(sizeof(g_IDT) - 1) | ((QWORD)(g_IDT) << 16); /* 注意小端方式，IDTR 本身占 48 B，因此只能用 QWORD 存放 */;
    /* 为提高效率，直接使用内联汇编 */
    __asm
    {
        lea eax, qwIDTR
        lidt [eax]
    }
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
    /* 768 号页表中 0 ~ 255 PTE 倍占用，用于映射实模式 1 MiB 内存空间 */
    VideoTextModePutString("[OK] Successfully initializes primitive memory pool.\r\n", VIDEO_TEXT_MODE_COLOR_OK);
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
@brief 初始化进程管理
*/
void InitializeProcess(void)
{
    g_GDT[5] = MAKE_SEGMENT_DESCRIPTOR(sizeof(TaskStateSegment) - 1, &g_TaskStateSegment, 0b0101, 0, 0, 1, 0, 0, 0, 0);
}