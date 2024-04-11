#include <Memory/AddressRangeDescriptor.h>
#include <Memory/PrimitiveMemoryManagement.h>
#include <IO/VideoTextMode.h>

/*
@brief 获取内存信息
@param lpMemoryAddressMap 内存地址图基址
@return void
@note 可用内存空间标记为 Available（蓝色），不可用内存空间标记为 UnAvailable（红色）
*/
void QueryMemoryInfo(LPMemoryAddressMap lpMemoryAddressMap)
{
    VideoTextModePrintFormatted("Detecting Available Memory Space.\r\n", VIDEO_TEXT_MODE_BACKGROUND_BLACK | VIDEO_TEXT_MODE_FOREGROUND_GREEN);
    while (lpMemoryAddressMap->dwLengthLow != 0) // 有效的 ARDS
    {
        if (lpMemoryAddressMap->dwType == 1) // 可用内存
        {
            VideoTextModePrintFormatted(
                "0x%x ~ 0x%x, %s\r\n", VIDEO_TEXT_MODE_BACKGROUND_BLACK | VIDEO_TEXT_MODE_FOREGROUND_BLUE,
                lpMemoryAddressMap->dwlpBaseAddrLow, 
                lpMemoryAddressMap->dwlpBaseAddrLow + lpMemoryAddressMap->dwLengthLow - 1,
                "Available"
            );
        }
        else
        {
            VideoTextModePrintFormatted(
                "0x%x ~ 0x%x, %s\r\n", VIDEO_TEXT_MODE_BACKGROUND_BLACK | VIDEO_TEXT_MODE_FOREGROUND_RED,
                lpMemoryAddressMap->dwlpBaseAddrLow, 
                lpMemoryAddressMap->dwlpBaseAddrLow + lpMemoryAddressMap->dwLengthLow - 1,
                "UnAvailable"
            );
        }
        lpMemoryAddressMap++;
    }
}