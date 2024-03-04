#include "SimpleDef.h"
#include "Util/stdlib.h"
#include "Interupt/IntExcept.h"
#include "IO/screen.h"

GeneralIntExceptionHandler(DWORD dwVector)
{
    VTextPutString("Interupt ", VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_RED | VTEXT_FOREGROUND_BRIGHT);
    char iv[33];
    VTextPutString(utoa(dwVector, iv, 16), VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_RED | VTEXT_FOREGROUND_BRIGHT);
    VTextPutString("\r\n", VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_RED | VTEXT_FOREGROUND_BRIGHT);
}
