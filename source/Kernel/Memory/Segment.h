#ifndef Memory_Segment_H
#define Memory_Segment_H
// 段选择子
#define SEGMENT_CODE  (0x1 << 3)
#define SEGMENT_DATA  (0x2 << 3)
#define SEGMENT_VCOLOR (0x3 << 3)
#define SEGMENT_VBLACKWHITE (0x4 << 3)
#define SEGMENT_VTEXT (0x5 << 3)
#endif