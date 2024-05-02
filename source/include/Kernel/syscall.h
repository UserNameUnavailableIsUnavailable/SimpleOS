#pragma once
#include <SimpleDef.h>
extern void* DispatchSyscall;
#define __NR_WriteConsole (0) /* 打印字符串 */

#define _syscall0(type, name) \
static inline type __sys_##name(void) \
{\
    __asm \
    { \
    __asm mov eax, __NR_##name \
    __asm int 0x80 \
    } \
}

#define _syscall1(type, name, type1, param1) \
static inline type __sys_##name(type1 param1) \
{ \
_Static_assert(sizeof(type1) == 4, "Parameter size must be 4 bytes."); \
    __asm \
    {\
        __asm mov eax, __NR_##name \
        __asm mov ebx, param1 \
        __asm int 0x80 \
    } \
}

#define _syscall2(type, name, type1, param1, type2, param2) \
static inline type __sys_##name(type1 param1, type2 param2) \
{ \
_Static_assert(sizeof(type1) == 4, "Parameter size must be 4 bytes."); \
_Static_assert(sizeof(type2) == 4, "Parameter size must be 4 bytes."); \
    __asm \
    {\
        __asm mov eax, __NR_##name \
        __asm mov ebx, param1 \
        __asm mov ecx, param2 \
        __asm int 0x80 \
    } \
}

#define _syscall3(type, name, type1, param1, type2, param2, type3, param3) \
static inline type __sys_##name(type1 param1, type2 param2) \
{ \
_Static_assert(sizeof(type1) == 4, "Parameter size must be 4 bytes."); \
_Static_assert(sizeof(type2) == 4, "Parameter size must be 4 bytes."); \
_Static_assert(sizeof(type2) == 4, "Parameter size must be 4 bytes."); \
    __asm \
    {\
        __asm mov eax, __NR_##name \
        __asm mov ebx, param1 \
        __asm mov ecx, param2 \
        __asm mov edx, param3 \
        __asm int 0x80 \
    } \
}

_syscall1(LONG, WriteConsole, LPCSTR, lpcStr)