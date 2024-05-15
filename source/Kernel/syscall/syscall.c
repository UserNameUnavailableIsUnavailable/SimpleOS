#include <Kernel/syscall.h>
#include <IO/VideoTextMode.h>
#include <ProcessThread/ProcessThread.h>

void* g_SyscallTable[] = {
    /* 0: WriteConsole */ VideoTextModePutString,
    /* 1: CreateProcess */ SimpleCreateProcess,
    /* 2: ReadCR3 */ __readcr3,
    /* 3: SetColor */ VideoTextModeSetColor,
    /* 4: GetColor */
};