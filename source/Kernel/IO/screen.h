#pragma once
#include "Kernel/SimpleDef.h"
extern DWORD __cdecl asm_LocateCursor();
extern void __cdecl asm_PositionCursor(DWORD dwPosition);
extern void __cdecl asm_PutChar(DWORD dwVtextOff, int nChar);
extern void __cdecl asm_ClearHost(void);