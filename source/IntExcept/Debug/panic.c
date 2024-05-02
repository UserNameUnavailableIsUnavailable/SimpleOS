#include <SimpleDef.h>
#include <IntExcept/Debug.h>
#include <Utility/intrinsic.h>
#include <IO/VideoTextMode.h>
#include <Utility/CLib.h>

void panic(LPCSTR lpcsFileName, DWORD dwLine, LPCSTR lpcsFunc, LPCSTR lpcsCondition)
{
    __asm
    {
        cli
    }
    kerror("[PANIC] %s in %s\r\nfile:%s\r\n:%d", lpcsCondition, lpcsFunc, lpcsFileName, dwLine);
    while (TRUE) 
    __asm 
    {
        hlt
    }
}