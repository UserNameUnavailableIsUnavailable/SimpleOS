#include <ProcessThread/ProcessThread.h>

DWORD GetLastError()
{
    return GetCurrentThread()->dwLastError;
}
