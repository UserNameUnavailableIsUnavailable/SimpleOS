#pragma once
#include <SimpleDef.h>
void panic(LPSTR lpsFileName, DWORD dwLine, LPCSTR lpcsFunc, LPCSTR lpcsCondition);
#define KERNEL_PANIC(...) panic(__FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)


#ifndef __SIMPLEOS_KERNEL_RELEASE__
#define KERNEL_ASSERT(CONDITION) \
    if (!(CONDITION)) KERNEL_PANIC(#CONDITION); /* 条件不满足，触发 panic */
#else
#define KERNEL_ASSERT(CONDITION) /* do nothing */
#endif