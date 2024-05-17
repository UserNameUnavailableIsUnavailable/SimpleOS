#include <SimpleDef.h>
#include <Synchronization/SpinLock.h>

typedef struct __Object
{
    DWORD dwObjectType;
    LPVOID lpResource;

} Object;