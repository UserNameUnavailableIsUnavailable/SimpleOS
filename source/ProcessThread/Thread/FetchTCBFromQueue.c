#include <ProcessThread/ProcessThread.h>

LPThreadControlBlock FetchTCBFromQueue(LPTCBQUEUE lpQueue)
{
    LPThreadControlBlock lpRet = lpQueue->lpNext;
    LPThreadControlBlock lpNext = lpRet->lpNext;
    lpQueue->lpNext = lpNext;
    lpNext->lpPrev = lpQueue;
    return lpRet;
}