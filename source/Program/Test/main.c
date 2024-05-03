#include <Utility/CLib.h>
#include <Utility/intrinsic.h>
#include <Kernel/syscall.h>

int main(int argc, char* argv[], char* envp[])
{
    printf("Main thread of system process established.\r\n");
    WORD wCS;
    WORD wDS;
    WORD wSS;
    __asm {
        mov wCS, cs
        mov wDS, ds
        mov wSS, ss
    }
    printf("CS = %x, DS = %x, SS = %x, EFLAGS = %x.\r\n", wCS, wDS, wSS, __readeflags());
    CreateProcess("Test", "", 0, NULL);
    while (1); /* system 进程的主线程永不退出 */
}