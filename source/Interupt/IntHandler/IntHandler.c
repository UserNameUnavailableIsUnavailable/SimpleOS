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




/* 33 个 Architecture defined 中断、异常和自定义软中断 */

// GeneralIntExceptHandler(0x00)
// GeneralIntExceptHandler(0x01)
// GeneralIntExceptHandler(0x02)
// GeneralIntExceptHandler(0x03)
// GeneralIntExceptHandler(0x04)
// GeneralIntExceptHandler(0x05)
// GeneralIntExceptHandler(0x06)
// GeneralIntExceptHandler(0x07)
// GeneralIntExceptHandler(0x08)
// GeneralIntExceptHandler(0x09)
// GeneralIntExceptHandler(0x0A)
// GeneralIntExceptHandler(0x0B)
// GeneralIntExceptHandler(0x0C)
// GeneralIntExceptHandler(0x0D)
// GeneralIntExceptHandler(0x0E)
// GeneralIntExceptHandler(0x0F)
// GeneralIntExceptHandler(0x10)
// GeneralIntExceptHandler(0x11)
// GeneralIntExceptHandler(0x12)
// GeneralIntExceptHandler(0x13)
// GeneralIntExceptHandler(0x14)
// GeneralIntExceptHandler(0x15)
// GeneralIntExceptHandler(0x16)
// GeneralIntExceptHandler(0x17)
// GeneralIntExceptHandler(0x18)
// GeneralIntExceptHandler(0x19)
// GeneralIntExceptHandler(0x1A)
// GeneralIntExceptHandler(0x1B)
// GeneralIntExceptHandler(0x1C)
// GeneralIntExceptHandler(0x1D)
// GeneralIntExceptHandler(0x1E)
// GeneralIntExceptHandler(0x1F)
// GeneralIntExceptHandler(0x20)