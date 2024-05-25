#include <ProcessThread/ProcessThread.h>

LPProcessControlBlock GetCurrentProcess()
{
    return GetCurrentThread()->lpProcess;
}