#pragma once
#include "SimpleDef.h"

#define CARRY_FLAG (0u) /* 进位表示 */ 
#define PARITY_FLAG (2u) /* 奇偶标志 */ 
#define AUXILIARY_FLAG (4u) /* 辅助进位标志 */
#define ZERO_FLAG (6u) /* 零标志 */ 
#define SIGN_FLAG (7u) /* 符号标志 */ 
#define TRAP_FLAG (8u) /* 陷入标志 */ 
#define INT_FLAG (9u) /* 中断标志 */ 
#define DIRECTION_FLAG (10u) /* 方向标志 */ 
#define OVERFLOW_FLAG (11u) /* 溢出标志 */ 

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

static inline DWORD __readeflags(void)
{
    __asm
    {
        pushfd
        mov eax, [esp]
        add esp, 4
    }
}

static inline DWORD __writeeflags(DWORD dwValue)
{
    __asm
    {
        push dwValue
        popfd
    }
}

static inline DWORD __readcr2()
{
    __asm mov eax, cr2
}