#include "Interupt/IntGate.h"

extern DWORD* g_dwIntProcAddr;
extern DWORD g_dwIntProcCnt;

#define IDT_COUNT (256u)
IntGateDescriptor g_IDT[IDT_COUNT];

void __cdecl InstallIDT(void)
{
    InitializePIC(); // 初始化 PIC
    FillIDT(g_IDT, IDT_COUNT, g_dwIntProcAddr, g_dwIntProcCnt);
    LoadIDT(g_IDT, g_dwIntProcCnt);
}
