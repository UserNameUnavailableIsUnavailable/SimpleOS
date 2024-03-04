#pragma once
#include "SimpleDef.h"

typedef DWORD EFLAGS;

#define CARRY_FLAG (0u) /* 进位表示 */ 
#define PARITY_FLAG (2u) /* 奇偶标志 */ 
#define AUXILIARY_FLAG (4u) /* 辅助进位标志 */
#define ZERO_FLAG (6u) /* 零标志 */ 
#define SIGN_FLAG (7u) /* 符号标志 */ 
#define TRAP_FLAG (8u) /* 陷入标志 */ 
#define INT_FLAG (9u) /* 中断标志 */ 
#define DIRECTION_FLAG (10u) /* 方向标志 */ 
#define OVERFLOW_FLAG (11u) /* 溢出标志 */ 

/*检查标志位是否打开 */
extern DWORD ReadEFLAGS(void);