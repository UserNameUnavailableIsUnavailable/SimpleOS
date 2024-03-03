#include "SimpleDef.h"
#include "Interupt/debug.h"
#include "Register/EFLAGS.h"
#include "IO/screen.h"
#include "Util/stdlib.h"

void panic(LPSTR lpsFileName, DWORD dwLine, LPCSTR lpcsFunc, LPCSTR lpcsCondition)
{
    __asm__("cli");
    DWORD dwEFLAGS = __ReadEFLAGS();
    char buf[33];
    VTextPutString("[ERROR]", VTEXT_COLOR_ERR);
    VTextPutString(" File: ", VTEXT_COLOR_ERR);
    VTextPutString(lpsFileName, VTEXT_COLOR_ERR);
    VTextPutString(" Line: ", VTEXT_COLOR_ERR);
    VTextPutString(utoa(dwLine, buf, 10), VTEXT_COLOR_ERR);
    VTextPutString(" Function: ", VTEXT_COLOR_ERR);
    VTextPutString(lpcsFunc, VTEXT_COLOR_ERR);
    VTextPutString(" Condition: ", VTEXT_COLOR_ERR);
    VTextPutString(lpcsCondition, VTEXT_COLOR_ERR);
    while (TRUE)
    {
        __asm__("hlt");
    }
}