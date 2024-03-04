#include "SimpleDef.h"
#include "Interupt/debug.h"
#include "Register/EFLAGS.h"
#include "IO/screen.h"
#include "Util/stdlib.h"

void panic(LPSTR lpsFileName, DWORD dwLine, LPCSTR lpcsFunc, LPCSTR lpcsCondition)
{
    __asm cli
    DWORD dwEFLAGS = ReadEFLAGS();
    char buf[33];
    VTextPrintFormatted("[ERROR] KERNEL_ASSERT failed: Enter into PANIC mode.\r\nFile: %s\r\nLine: %u\r\nFunction: %s\r\nCondition: %s\r\n", VTEXT_COLOR_ERR, lpsFileName, dwLine, lpcsFunc, lpcsCondition);
    while (TRUE)
    {
        __asm hlt
    }
}