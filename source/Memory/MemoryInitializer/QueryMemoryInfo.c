#include "Memory/QueryMemoryInfo.h"
#include "IO/screen.h"

void QueryMemoryInfo(LPMemoryAddressMap lpMemoryAddressMap)
{
    while (lpMemoryAddressMap->dwLengthLow != 0) // 本段内存长度非零
    {
        VTextPrintFormatted("Detecting Available Memory Space.\r\n", VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_GREEN);
        if (lpMemoryAddressMap->dwType != 0)
            VTextPrintFormatted(
                "%x ~ %x, %s\r\n", VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_BLUE,
                lpMemoryAddressMap->dwBaseAddrLow, 
                lpMemoryAddressMap->dwBaseAddrLow + lpMemoryAddressMap->dwLengthLow - 1,
                "Available"
            );
        else
            if (lpMemoryAddressMap->dwType != 0)
                VTextPrintFormatted(
                    "%x ~ %x, %s\r\n", VTEXT_BACKGROUND_BLACK | VTEXT_FOREGROUND_BLUE,
                    lpMemoryAddressMap->dwBaseAddrLow, 
                    lpMemoryAddressMap->dwBaseAddrLow + lpMemoryAddressMap->dwLengthLow - 1,
                    "UnAvailable"
                );
        lpMemoryAddressMap++;
    }
}