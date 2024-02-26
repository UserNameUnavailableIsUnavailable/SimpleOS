#include "SimpleDef.h"
#include "Interupt/IntGate.h"

extern volatile const DWORD g_IntProcCnt;
extern PDWORD g_IntProc;
extern 

IntGateDescriptor igd[256] = { 0 };

static void InitializeIDT()
{
    for (int i = 0; i < g_IntProcCnt; i++)
    {
        igd[i].dwOffset = g_IntProc[i];
        igd[i].qwSegSel = SEGMENT_CODE;
        igd[i].bDPL = IG_KERNEL;
        igd[i].bFlag_P = IG_PRESENT;
    }
}