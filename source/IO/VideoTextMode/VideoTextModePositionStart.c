#include <IO/VideoTextMode.h>
#include <Utility/intrinsic.h>

/*
@brief 设置屏幕的显存起始地址
@param wPosition 显存地址
@return void
*/
void __cdecl VideoTextModePositionStart(WORD wPosition)
{
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_START_ADDR_HIGH);
    __outbyte(CRT_CONTROLLER_DATA_REG, wPosition >> 8);
    __outbyte(CRT_CONTROLLER_ADDR_REG, CRT_CONTROLLER_START_ADDR_LOW);
    __outbyte(CRT_CONTROLLER_DATA_REG, wPosition);
}