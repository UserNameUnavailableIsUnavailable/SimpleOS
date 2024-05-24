#include <ProcessThread/ProcessThread.h>

void SetLastError(DWORD dwErrorCode)
{
    GetCurrentThread()->dwLastError = dwErrorCode;
}
