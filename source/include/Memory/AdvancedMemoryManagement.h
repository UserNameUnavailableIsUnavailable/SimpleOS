#pragma once
#include <SimpleDef.h>
#include <Memory/Paging.h>

DWORD AllocatePageForKernel(int ncPages, DWORD dwControlBits, LPVOID* lpSave);
DWORD AllocateFrame(LPVOID dwVirtualAddress);
DWORD HandlePageFault(DWORD dwPrivilegeLevel);
DWORD FreeFrame(DWORD_PTR dwlpPhysicalFrame);
DWORD FreePage(LPVOID lpVirtualPage, DWORD dwCount);