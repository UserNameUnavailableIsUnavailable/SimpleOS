#include <SimpleDef.h>
#include <IntExcept/Debug.h>
#include <Utility/intrinsic.h>
#include <IO/VideoTextMode.h>
#include <Utility/stdlib.h>

void panic(LPSTR lpsFileName, DWORD dwLine, LPCSTR lpcsFunc, LPCSTR lpcsCondition)
{
    __asm cli
    DWORD dwEFLAGS = __readeflags();
    VideoTextModePrintFormatted("[ERROR] PANIC: KERNEL_ASSERT failed.\r\nFile: %s\r\nLine: %u\r\nFunction: %s\r\nCondition: %s\r\n", VIDEO_TEXT_MODE_COLOR_ERR, lpsFileName, dwLine, lpcsFunc, lpcsCondition);
    while (TRUE)
    {
        __asm hlt
    }
}