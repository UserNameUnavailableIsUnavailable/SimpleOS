#pragma once
#include "SimpleDef.h"

#define CRT_CONTROLLER_ADDR_REG (0x03D4) /* CRT 地址端口 */
#define CRT_CONTROLLER_DATA_REG (0x03D5) /* CRT 数据端口 */
#define CRT_CONTROLLER_CURSOR_LOCATION_HIGH (0x0E) /* 选项：光标地址高字节 */
#define CRT_CONTROLLER_CURSOR_LOCATION_LOW (0x0F)
#define VTEXT_LIMIT (0x7FFF) /* 显存文本段内有效地址 0 ~ 0x7FFF */

void __cdecl VTextPositionCursor(WORD wPosition);
WORD __cdecl VTextLocateCursor(void);
void __cdecl VTextClear(void);
int __cdecl VTextPutCharWithAttr(int nChar);
int __cdecl VTextPutString(PCSTR pcstr, int nColor);