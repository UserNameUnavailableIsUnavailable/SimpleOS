#pragma once
#include "SimpleDef.h"
#define _8259A_

/* 中断门描述符 */
typedef QWORD IntGateDescriptor;


/* 拼接中断门描述符 */
#define MakeIntGateDescriptor(ig_offset, ig_selector, ig_dpl, ig_p) \
( \
    ((QWORD) ig_offset & 0x0000FFFFllu) | /* [15:0] 偏移量低 16 位 */ \
    ((QWORD) ig_selector << 16) | /* [31:16] 选择子 */ \
    (0b0000111000000000llu << 32) | /* [36:32] Reserved; [44:37] 固定标识 */ \
    ((QWORD)ig_dpl << 45) | /* [46:45] DPL */ \
    ((QWORD)ig_p << 47) | /* [47] Present bit */ \
    (((QWORD)ig_offset & 0xFFFF0000llu) << 32) /* [63:48] 偏移量高 16 位 */ \
)

// typedef struct 
// {
//     DWORD dwOffset;
//     QWORD qwSegSel;
//     BYTE bDPL;
//     BYTE bFlag_P;
// } IntGateDescriptor, *PIntGateDescriptor;

#define IG_PRESENT (1)
#define IG_ABSENT (0)
#define IG_USER (3)
#define IG_KERNEL (0)

void __cdecl InitializePIC(void); /* 初始化 PIC 芯片 */
void __cdecl FillIDT(IntGateDescriptor* idt, DWORD dwAvl, const DWORD* intProcAddr, DWORD dwCnt); /* 填写IDT */
void __cdecl LoadIDT(IntGateDescriptor* p_IDT, DWORD dwCnt);
void __cdecl InstallIDT(void);