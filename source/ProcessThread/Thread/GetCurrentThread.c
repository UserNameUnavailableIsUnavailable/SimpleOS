#include <ProcessThread/ProcessThread.h>

__declspec(naked) LPThreadControlBlock GetCurrentThread()
{
    __asm
    {
        mov eax, esp
        and eax, 0xFFFFE000
        ret
    }
}