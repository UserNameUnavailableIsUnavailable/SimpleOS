#include <ProcessThread/ProcessThread.h>

LPThreadControlBlock GetCurrentThread()
{
    __asm
    {
        mov eax, esp
        and eax, 0xFFFFE000
    }
}