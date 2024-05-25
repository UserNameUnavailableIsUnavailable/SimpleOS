#include <SimpleDef.h>
#include <IntExcept/Debug.h>
#include <Utility/intrinsic.h>
#include <IO/VideoTextMode.h>
#include <Utility/CLib.h>

void panic(LPCSTR lpszFileName, DWORD dwLine, LPCSTR lpszFunc, LPCSTR lpszCondition)
{
    __asm
    {
        cli
    }
    kerror("[PANIC] %s in %s\r\nfile:%s\r\n:%d", lpszCondition, lpszFunc, lpszFileName, dwLine);
    while (TRUE) 
    __asm 
    {
        hlt
    }
}