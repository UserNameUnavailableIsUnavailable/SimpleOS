#pragma once
#include "SimpleDef.h"
typedef QWORD IntGateDescriptor;
#define IG_PRESENT (1)
#define IG_ABSENT (0)
#define IG_USER (3)
#define IG_KERNEL (0)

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

typedef struct
{
    BOOL defined; // 是否有定义
    DWORD bVector; // 中断向量号
    PCSTR pcsName; // 中断详细名称
    BOOL hasErrCode; // 是否返回错误码
    PVOID pHandler; // 中断例程入口地址
} IntExcept;

typedef struct
{
    DWORD dwGS, dwFS, dwES, dwDS, dwSS;
    DWORD dwEDI, dwESI, dwEBP, dwESP, dwEBX, dwEDX, dwECX, dwEAX;
    DWORD dwVector;
    DWORD dwErrorCode;
    DWORD dwEIP;
    DWORD dwCS;
    DWORD dwEFLAGS;
} IntExceptContext; // 中断、异常现场


void IntExceptRoutine(IntExceptContext int_except_context);
void __cdecl InstallIDT(void);