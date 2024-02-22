#include "IO/stdio.h"
int SimpleMain(void)
{
    // VTextClearHost();
    // VTextPutString("\r\n");
    // VTextPutString("\r\n");
    VTextPutString("Welcome to SimpleOS world!\r\n", 0b00001010);
    // ClearHost();
    while (1);
}