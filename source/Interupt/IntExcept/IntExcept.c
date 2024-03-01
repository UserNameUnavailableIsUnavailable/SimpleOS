#define _8259A_
#include "SimpleDef.h"
#include "Util/stdlib.h"
#include "IO/port.h"
#include "Interupt/IntExcept.h"
#include "IO/screen.h"
#include "Memory/Segment.h"
#include "Interupt/PIC.h"
#include "Interupt/Clock.h"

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
    VTextPutString("Interupt 0x", VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_RED | VTEXT_FOREGROUND_BRIGHT);
    char buf[33];    
    VTextPutString(utoa(int_except_context.dwVector, buf, 16), VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_RED | VTEXT_FOREGROUND_BRIGHT);\
    VTextPutString("\r\n", VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_RED | VTEXT_FOREGROUND_BRIGHT);\
}

/* 初始化 PIC 用于接收外部中断 */
void __cdecl InitializePIC(void)
{
#ifdef _8259A_
    /* 初始化主片 */
    outb(PIC_MASTER_CTRL_PORT, 0x11);
    outb(PIC_MASTER_DATA_PORT, 0x20); // 0x20 ~ 0x27
    outb(PIC_MASTER_DATA_PORT, 0x04); // IRQ2 接 slave
    outb(PIC_MASTER_DATA_PORT, 0x01); //EOI
    /* 初始化从片 */
    outb(PIC_SLAVE_CTRL_PORT, 0x11);
    outb(PIC_SLAVE_DATA_PORT, 0x28);
    outb(PIC_SLAVE_DATA_PORT, 0x02); // 连接到主片的 IRQ2
    outb(PIC_SLAVE_DATA_PORT, 0x01); //EOI

    outb(PIC_MASTER_DATA_PORT, 0xFE); // 打开时钟中断
    outb(PIC_SLAVE_DATA_PORT, 0xFF);
#endif
    VTextPutString("[OK] Successfully initialize PIC.\r\n", VTEXT_FOREGROUND_BROWN | VTEXT_FOREGROUND_BRIGHT | VTEXT_BACKGROUND_BLACK);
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
//  [47:16]       [15:0]
// IDT base   limit (in bytes)
void __cdecl LoadIDT(const IntGateDescriptor* lpIDT, DWORD dwCnt)
{
    QWORD qwIDTR = (QWORD)((dwCnt << 3)  - 1) | ((QWORD)(lpIDT) << 16); // 注意小端方式，IDTR 本身占 48 B，因此只能用 QWORD 存放
    __asm__(
        "lidt %[qwIDTR]"
        :
        : [qwIDTR] "m" (qwIDTR)
        ); // lidt [qwIDTR]
    char strCnt[33];
    VTextPutString("[OK] Successfully install ", VTEXT_FOREGROUND_BROWN | VTEXT_FOREGROUND_BRIGHT | VTEXT_BACKGROUND_BLACK);
    VTextPutString(utoa(dwCnt, strCnt, 10), VTEXT_FOREGROUND_BROWN | VTEXT_FOREGROUND_BRIGHT | VTEXT_BACKGROUND_BLACK);
    VTextPutString(" IDT Entries.\r\n", VTEXT_FOREGROUND_BROWN | VTEXT_FOREGROUND_BRIGHT | VTEXT_BACKGROUND_BLACK);
}

void __cdecl InstallIDT(void)
{
    InitializePIC(); // 初始化 PIC
    InitializePIT(); // 初始化 PIT
    FillIDT(g_IDT, IDT_COUNT, g_alpIntExceptProc, g_dwIntExceptProcCnt);
    LoadIDT(g_IDT, g_dwIntExceptProcCnt);
}