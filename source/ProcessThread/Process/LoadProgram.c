#include <SimpleDef.h>
#include <FileSystem/Disk.h>
#include <Memory/Paging.h>
#include <Memory/Heap.h>
#include <ProcessThread/ProcessThread.h>
#include <Utility/CLib.h>

LPVOID LoadProgram(LPCSTR lpPath)
{
    LPThreadControlBlock lpCurrentThread = (LPVOID)((DWORD)&lpCurrentThread & 0xFFFFE000); /* 当前栈底保存线程 PCB */
    if (0 == strcmp(lpPath, "Test")) /* 装载测试文件 */
    {
        LPVOID lpProgramBits;
        LPVOID lpFileContent;
        AllocatePageForUser(3, PTE_USER, &lpProgramBits);
        AllocatePageForUser(3, PTE_USER, &lpFileContent);
        ReadDisk((LPVOID)lpFileContent, 200, 1);
        return ResolveELF32(lpFileContent);
    }
}