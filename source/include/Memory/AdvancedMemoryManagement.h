#pragma once
#include <SimpleDef.h>
#include <Memory/Paging.h>

DWORD PageFaultHandler(DWORD dwPrivilegeLevel);

LPVOID __cdecl KernelVirtualPageAllocate(int ncPages);

DWORD __cdecl PhysicalFrameAllocate(LPVOID dwVirtualAddress, DWORD dwControlBits);