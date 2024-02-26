#pragma once
#include "SimpleDef.h"
#include "Memory/Segment.h"

typedef WORD INT_DESCRIPTOR;

typedef struct 
{
    DWORD dwOffset;
    QWORD qwSegSel;
    BYTE bDPL;
    BYTE bFlag_P;
} IntGateDescriptor, *PIntGateDescriptor;

#define IG_PRESENT (1)
#define IG_ABSENT (0)
#define IG_USER (3)
#define IG_KERNEL (0)
