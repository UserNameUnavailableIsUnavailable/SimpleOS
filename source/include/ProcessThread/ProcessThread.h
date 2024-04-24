#pragma once
#include <SimpleDef.h>
#include <Memory/Segmentation.h>

typedef enum __PROCESS_STATUS
{
    PROCESS_SPAWNED, /* 创建 */
    PROCESS_READY, /* 就绪 */
    PROCESS_BLOCKED, /* 阻塞 */
    PROCESS_RUNNING, /* 运行 */
    PROCESS_ABORT, /* 中止 */
    PROCESS_TERMINATED, /* 终止 */
} PROCESS_STATUS;

// typedef struct __ProcessControlBlock
// {

// } ProcessControlBlock, LPProcessControlBlock;

typedef enum __THREAD_STATUS
{
    THREAD_SPAWNED,
    THREAD_READY,
    THREAD_BLOCKED,
    THREAD_SUSPENDED,
    THREAD_RUNNING,
    THREAD_JOINED
} THREAD_STATUS;

typedef LPVOID LPTHREAD_START_ROUTINE; /* 线程入口地址 */

/* typedef struct __ProcessControlBlock */
/* { */

/* } ProcessControlBlock, *LPProcessControlBlock; */


typedef struct __KernelThreadContext
{
    DWORD_PTR dwlpEBX, dwlpESI, dwlpEDI, dwlpEBP, dwlpEIP; /* EAX ECX EDX 为 scrach register */
    
} KernelThreadContext, LPKernelThreadContext;

// typedef struct __ProcessControlBlock
// {

// } ProcessControlBlock, LPProcessControlBlock;

typedef struct __RegisterSet
{
    DWORD dwCS, dwSS, dwDS; /* special segment registers */
    DWORD dwES, dwFS, dwGS; /* common segment registers */
    DWORD dwEAX, dwECX, dwEDX; /* scrach registers */
    DWORD dwEBX, dwESI, dwEDI; /* addressing */
    DWORD dwEBP, dwESP; /* stack addressing */
    DWORD dwEIP; /* instruction pointer*/
} RegisterSet, LPRegisterSet;

/* 线程控制块 */
typedef struct __ThreadControlBlock
{
    struct __ThreadControlBlock* lpPrev;
    QWORD qwThreadId; /* 线程 Id */
    LPVOID lpThreadStack; /* 线程使用的堆栈 */
    DWORD dwStackSize; /* 线程堆栈大小 */
    THREAD_STATUS threadStatus; /* 线程状态 */
    DWORD_PTR dwlpStartAddress; /* 线程入口地址 */
    struct __ThreadControlBlock* lpNext;
} ThreadControlBlock, *LPThreadControlBlock, *LPThreadQueue;

/*
@breif 任务状态段 TSS
*/
typedef struct __TaskStateSegment
{
    DWORD dwPreviousTasklink; /* 上一项任务的段选择子 */
    DWORD dwRing0ESP;
    DWORD dwRing0StaskSegment;
    DWORD dwRing1ESP;
    DWORD dwRing1StackSegment;
    DWORD dwRing2ESP;
    DWORD dwRing2StackSegment;
    DWORD dwCR3;
    DWORD dwEIP;
    DWORD dwEFLAGS;
    DWORD dwEAX, dwECX, dwEDX, dwEBX, dwESP, dwEBP, dwESI, dwEDI;
    DWORD dwES, dwCS, dwSS, dwDS, dwFS, dwGS;
    DWORD dwLDTSegmentSelector;
    WORD wDebugTrap;
    WORD wIOMapBaseAddress;
} TaskStateSegment, LPTaskStateSegment;

#define MAKE_TASK_GATE_DESCRIPTOR(P, DPL, TSS_SELECTOR) MAKE_SEGMENT_DESCRIPTOR()

LPThreadControlBlock* CreateKernelThread(
    DWORD dwStackSize,
    LPTHREAD_START_ROUTINE lpStartAddress,
    LPVOID lpParameter,
    DWORD dwCreationFlags,
    LPVOID lpThreadId
);