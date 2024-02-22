#pragma once
#include "SimpleDef.h"
extern DWORD __cdecl asm_VTextLocateCursor();
extern void __cdecl asm_VTextPositionCursor(DWORD dwPosition);
extern void __cdecl asm_VTextPutChar(DWORD dwVtextOff, int nChar);
extern void __cdecl asm_VTextClearHost(void);