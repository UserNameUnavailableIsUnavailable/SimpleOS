#include <Utility/CLib.h>
int main(int argc, char* argv[], char* envp[])
{
    printf("Main thread of system process established.\r\n");
    while (1); /* system 进程的主线程永不退出 */
}