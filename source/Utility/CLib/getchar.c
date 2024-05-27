#include <IO/Keyboard.h>
#include <Kernel/syscall.h>


int getchar()
{
    return GetChar();
}