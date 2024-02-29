#include "SimpleDef.h"
#include "Interupt/IntGate.h"
#include "Util/stdlib.h"
#include "Interupt/PIC.h"
#include "IO/port.h"
#include "IO/screen.h"
#include "Memory/Segment.h"

/* 初始化 PIC 用于接收外部中断 */
void __cdecl InitializePIC(void)
{
#if defined(_8259A_)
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
* @param p_IDT IDT 基址
* @param dwAvl IDT 可分配表项数
* @param pProcAddr 指向的数组中保存了每个中断向量 32 位入口地址
* @param dwCnt 中断向量数
* @return void
*/
void __cdecl FillIDT(IntGateDescriptor* p_IDT, DWORD dwAvl, const DWORD* pProcAddr, DWORD dwCnt)
{
    int i;
    for (i = 0; i < dwCnt && i < dwAvl; i++)
    {
        p_IDT[i] = MakeIntGateDescriptor(pProcAddr[i], SEGMENT_CODE, IG_KERNEL, IG_PRESENT);
    }
}

/* 加载 IDT */
/*
* @param p_IDT IDT 基址
* @param dwCnt IDT 中的表项数
* @return void
*/
//  [47:16]       [15:0]
// IDT base   limit (in bytes)
void __cdecl LoadIDT(IntGateDescriptor* p_IDT, DWORD dwCnt)
{
    QWORD qwIDTR = (QWORD)((dwCnt << 3)  - 1) | ((QWORD)(p_IDT) << 16); // 注意小端方式，IDTR 本身占 48 B，因此只能用 QWORD 存放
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