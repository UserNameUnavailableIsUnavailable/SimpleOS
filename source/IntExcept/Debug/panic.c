#include <SimpleDef.h>
#include <IntExcept/Debug.h>
#include <Utility/intrinsic.h>
#include <IO/VideoTextMode.h>
#include <Utility/CLib.h>

void panic(LPSTR lpsFileName, DWORD dwLine, LPCSTR lpcsFunc, LPCSTR lpcsCondition)
{
    __asm cli
    DWORD dwEFLAGS = __readeflags();
    kerror(
            "[ERROR] PANIC: KERNEL_ASSERT failed.\r\nFile: %s\r\nLine: %u\r\nFunction: %s\r\nCondition: %s\r\n",
            lpsFileName,
            dwLine,
            lpcsFunc,
            lpcsCondition
        );
    while (TRUE)
    {
        __asm hlt
    }
}