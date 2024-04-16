#pragma once
#include <SimpleDef.h>

typedef enum __PROCESS_STATUS_ENUM
{
    PROCESS_SPAWNED,
    PROCESS_READY,
    PROCESS_BLOCKED,
    PROCESS_RUNNING,
    PROCESS_TERMINATED
} PROCESS_STATUS_ENUM;

typedef struct __ProcessControlBlock
{

} ProcessControlBlock, *LPProcessControlBlock;

typedef struct __ThreadControlBlock
{
    
    
} ThreadControlBlock, *LPThreadControlBlock;