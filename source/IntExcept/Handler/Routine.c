#define _8259A_
#include <SimpleDef.h>
#include <Utility/stdlib.h>
#include <Utility/intrinsic.h>
#include <IntExcept/IntExcept.h>
#include <IntExcept/Debug.h>
#include <IO/VideoTextMode.h>
#include <Memory/Segment.h>
#include <IntExcept/PIC.h>
#include <IntExcept/Clock.h>
#include <IntExcept/Debug.h>
#include <Memory/AdvancedMemoryManagement.h>

extern const DWORD g_dwIntExceptProcCnt;
extern LPCVOID* const g_alpIntExceptProc;
/* 中断门描述符 */
#define IDT_COUNT (256)
IntGateDescriptor g_IDT[IDT_COUNT];

static void __cdecl InitializePIC(void); /* 初始化 PIC 芯片 */
static void __cdecl FillIDT(IntGateDescriptor* idt, DWORD dwAvl, LPCVOID* g_alpIntExceptProc, DWORD dwCnt); /* 填写IDT */
static void __cdecl LoadIDT(const IntGateDescriptor* lpIDT, DWORD dwCnt);
void __cdecl InstallIDT(void);


void IntExceptRoutine(IntExceptContext int_except_context)
{
    VideoTextModePrintFormatted("IntExcept 0x%x.\r\n", VIDEO_TEXT_MODE_FOREGROUND_MAGENTA | VIDEO_TEXT_MODE_FOREGROUND_BRIGHT | VIDEO_TEXT_MODE_BACKGROUND_BLACK, int_except_context.dwVector);
    if (int_except_context.dwVector == 0xE) /* 缺页中断 */
    {
        DWORD dwStatus = PageFaultHandler(0);
        KERNEL_ASSERT(dwStatus == MEMORY_ALLOCATE_SUCCESS);
    }
}

/* 初始化 PIC 用于接收外部中断 */
void __cdecl InitializePIC(void)
{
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
    VideoTextModePutString("[OK] Successfully initialize PIC.\r\n", VIDEO_TEXT_MODE_COLOR_OK);
}

/* 填写 IDT */
/*
* @param lpIDT IDT 基址
* @param dwAvl IDT 可分配表项数
* @param lpProcAddr 指向的数组中保存了每个中断向量 32 位入口地址
* @param dwCnt 中断向量数
* @return void
*/
void __cdecl FillIDT(IntGateDescriptor* lpIDT, DWORD dwAvl, LPCVOID* lpProcAddr, DWORD dwCnt)
{
    int i;
    for (i = 0; i < dwCnt && i < dwAvl; i++)
    {
        lpIDT[i] = MakeIntGateDescriptor(lpProcAddr[i], SEGMENT_CODE, IG_KERNEL, IG_PRESENT);
    }
}

/* 加载 IDT */
/*
* @param lpIDT IDT 基址
* @param dwCnt IDT 中的表项数
* @return void
*/
/* [47:16]       [15:0] */
/* IDT base   limit (in bytes) */
void __cdecl LoadIDT(const IntGateDescriptor* lpIDT, DWORD dwCnt)
{
    QWORD qwIDTR = (QWORD)((dwCnt << 3)  - 1) | ((QWORD)(lpIDT) << 16); /* 注意小端方式，IDTR 本身占 48 B，因此只能用 QWORD 存放 */
    /* __asm__( */
    /* "lidt %[qwIDTR]" */
    /* : */
    /* : [qwIDTR] "m" (qwIDTR) */
    /* ); // lidt [qwIDTR] */
    __asm
    {
        lidt qwIDTR
    }
    char strCnt[33];
    VideoTextModePrintFormatted("[OK] Successfully install %u IDT Entries.\r\n", VIDEO_TEXT_MODE_COLOR_OK, dwCnt);
}

void __cdecl InstallIDT(void)
{
    InitializePIC(); /* 初始化 PIC */
    InitializePIT(); /* 初始化 PIT */
    FillIDT(g_IDT, IDT_COUNT, g_alpIntExceptProc, g_dwIntExceptProcCnt);
    LoadIDT(g_IDT, g_dwIntExceptProcCnt);
}