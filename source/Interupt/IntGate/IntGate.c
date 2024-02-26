#include "SimpleDef.h"
#include "Interupt/IntGate.h"

/* 拼接中断门描述符 */
#define MakeIntGateDescriptor(ig_offset, ig_selector, ig_dpl, ig_p) \
( \
    ((DWORD) ig_offset & 0x0000'FFFFU) | /* [15:0] 偏移量低 16 位 */ \
    ((DWORD) ig_selector << 16U) | /* [31:16] 选择子 */ \
    (0b0000'1111'0000'0000U << 32U) | /* [36:32] Reserved; [44:37] 固定标识 */ \
    (ig_dpl << 45U) | /* [46:45] DPL */ \
    (ig_p << 47U) | /* [47] Present bit */ \
    (((DWORD)ig_offset & 0xFFFF'0000U) << 48U) /* [63:48] 偏移量高 16 位 */ \
)
