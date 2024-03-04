#pragma once
#include "SimpleDef.h"

static inline void __outbyte(WORD wPort, BYTE bData)
{
    __asm
    {
        push edx
        mov dx, wPort
        mov al, bData
        out dx, al
        pop edx
    }
}

static inline void __outword(WORD wPort, WORD wData)
{
    __asm
    {
        push edx
        mov dx, wPort
        mov ax, wData
        out dx, ax
        pop edx
    }
}

static inline void __outdword(WORD wPort, DWORD dwData)
{
    __asm
    {
        push edx
        mov dx, wPort
        mov eax, dwData
        out dx, eax
        pop edx
    }
}

static inline BYTE __inbyte(WORD wPort)
{
    __asm
    {
        push edx
        mov dx, wPort
        in al, dx
        pop edx
    }
}


static inline WORD __inword(WORD wPort)
{
    __asm
    {
        push edx
        mov dx, wPort
        in ax, dx
        pop edx
    }
}

static inline DWORD __indword(WORD wPort)
{
    __asm
    {
        push edx
        mov dx, wPort
        in eax, dx
        pop edx
    }
}