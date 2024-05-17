#include <SimpleDef.h>

typedef struct __declspec(align(2)) __ArenaDescriptor
{
    WORD wGranularity; /* 内存分配粒度 */
    WORD wszHeader; /* 头部大小 */
    WORD wBitmapSearchIndex; /* 位图查询索引 */
    WORD wszBitmap; /* 位图大小 */
    struct __ArenaDescriptor* lpPrevious; /* 指向上个 Arena */
    struct __ArenaDescriptor* lpNext; /* 下个 Arena */
} ArenaDescriptor, *LPArenaDescriptor;
