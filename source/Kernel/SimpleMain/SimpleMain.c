#include "IO/screen.h"
int SimpleMain(void)
{
    // VTextClear();
    VTextPutString("Welcome to SimpleOS world!\r\n", 0b00001010);
    while (1);
}