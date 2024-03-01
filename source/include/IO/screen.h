#pragma once
#include "SimpleDef.h"

#define VTEXT_FOREGROUND_BLACK (0)
#define VTEXT_FOREGROUND_BLUE (1)
#define VTEXT_FOREGROUND_GREEN (2)
#define VTEXT_FOREGROUND_CYAN (3)
#define VTEXT_FOREGROUND_RED (4)
#define VTEXT_FOREGROUND_MAGENTA (5)
#define VTEXT_FOREGROUND_BROWN (6)
#define VTEXT_FOREGROUND_WHITE (7)
#define VTEXT_FOREGROUND_BRIGHT (8)
#define VTEXT_BACKGROUND_BLACK (0 << 4)
#define VTEXT_BACKGROUND_BLUE (1 << 4)
#define VTEXT_BACKGROUND_GREEN (2 << 4)
#define VTEXT_BACKGROUND_CYAN (3 << 4)
#define VTEXT_BACKGROUND_RED (4 << 4)
#define VTEXT_BACKGROUND_MAGENTA (5 << 4)
#define VTEXT_BACKGROUND_BROWN (6 << 4)
#define VTEXT_BACKGROUND_WHITE (7 << 4)
#define VTEXT_BACKGROUND_FLASH (1 << 7)

#define CRT_CONTROLLER_ADDR_REG (0x03D4) /* CRT 地址端口 */
#define CRT_CONTROLLER_DATA_REG (0x03D5) /* CRT 数据端口 */
#define CRT_CONTROLLER_START_ADDR_HIGH (0x0C) /* 显示起始地址高 8 位 */
#define CRT_CONTROLLER_START_ADDR_LOW (0x0D) /* 显示起始地址低 8 位 */
#define CRT_CONTROLLER_CURSOR_LOCATION_HIGH (0x0E) /* 选项：光标地址高字节 */
#define CRT_CONTROLLER_CURSOR_LOCATION_LOW (0x0F)

#define VTEXT_LIMIT (0x7F7F) /* 显存文本段内有效地址 0 ~ 0x7FFF，考虑到 80 * 25模式下每行占 160 字节，故实际可用范围为 0 ~ 0x7F7F */
#define VTEXT_LINE_LIMIT (203) /* 80 * 25 模式下最多容纳 204 行文字，范围为 0 ~ 203 */

void __cdecl VTextClear(void);
int __cdecl VTextPutChar(int nChar);
int __cdecl VTextPutString(PCSTR pcstr, int nColor);