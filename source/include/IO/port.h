#pragma once
#include "SimpleDef.h"

static inline void outb(WORD wPort, BYTE bData)
{
    __asm__(
        "outb %b[bData], %w[wPort]\n"
        :
        : [wPort] "Nd" (wPort), [bData] "a" (bData)
    );
}

static inline void outw(WORD wPort, WORD wData)
{
    __asm__(
        "outw %w[wData], %w[wPort]\n"
        :
        : [wPort] "Nd" (wPort), [wData] "a" (wData)
    );
}

static inline void outl(WORD wPort, DWORD dwData)
{
    __asm__(
        "outl %d[dwData], %w[wPort]\n"
        :
        : [wPort] "Nd" (wPort), [dwData] "a" (dwData)
    ); 
}

static inline BYTE inb(WORD wPort)
{
    BYTE bData;
    __asm__(
        "inb %w[wPort], %b[bData]\n"
        : [bData] "=a" (bData)
        : [wPort] "Nd" (wPort)
    );
    return bData;
}


static inline WORD inw(WORD wPort)
{
    WORD wData;
    __asm__(
        "inw %w[wPort] %w[bData]\n"
        : [bData] "=a" (wData)
        : [wPort] "Nd" (wPort)
    );
    return wData;
}

static inline DWORD inl(WORD wPort)
{
    DWORD dwData;
    __asm__(
        "inl %w[wPort] %d[dwData]\n"
        : [dwData] "=a" (dwData)
        : [wPort] "Nd" (wPort)
    );
    return dwData;
}