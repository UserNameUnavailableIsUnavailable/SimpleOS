#pragma once
#include <SimpleDef.h>
#include <Memory/PageScheme.h>
typedef DWORD PageDirectoryEntry;
volatile PageDirectoryEntry *g_lpvPageDirectory = (LPVOID)KERNEL_PAGE_DIRECTORY_BASE;
