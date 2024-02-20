#include "Kernel/IO/stdio.h"
int SimpleMain(void)
{
    ClearHost();
    PutString("\r\n");
    PutString("\r\n");
    PutString("Welcome to SimpleOS world!");
    // ClearHost();
    while (1);
}