#include <Kernel/syscall.h>
#include <IO/VideoTextMode.h>

void* g_SyscallTable[] = {
    /* 0: WriteConsole */ VideoTextModePutString
};