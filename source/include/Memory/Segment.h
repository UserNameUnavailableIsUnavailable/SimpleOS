#pragma once
#include <SimpleDef.h>

/* Segment Descriptor */
/* // 平坦模型，地址从0开始 */
#define SEGMENT_DESCRITOR_BASE  (0)
/* // 段大小限制，平坦模型，32位全1，4 GiB */
#define SEGMENT_DESCRIPTOR_LIMIT  ((0b1111 << 48) | 0xffff) 
/* // Type字段，共四位，以下字段分别对应这四位，根据需要设定 */
/* accessed */
#define SEGMENT_DESCRIPTOR_TYPE_ACCESSED  (0b1 << 40)
/* writable for data and readable for code (writable indicates readable) */
#define SEGMENT_DESCRIPTOR_TYPE_WRITE_READ  (0b1 << 41) 
/* expand-down for data or conforming for code */
#define SEGMENT_DESCRIPTOR_TYPE_EXPAND_CONFORM  (0b1 << 42) 
/* code (#11 = 1) or data (#11 = 0) */
#define SEGMENT_DESCRIPTOR_TYPE_CODE  (0b1 << 43) 
/* // code/data（S=1）或 SYSTEM（S=0）段 segment for code/data (S set) or system (S clear) */
#define SEGMENT_DESCRIPTOR_S_CODEDATA  (0b1 << 44) 
/* // 描述符特权级（只使用两种特权级，对应目态和管态）user mode, kernel mode by default */
#define SEGMENT_DESCRIPTOR_DPL_USER  (0b11 << 45) 
/* // 段是否在内存中 present (P set), not present (P clear) */
#define SEGMENT_DESCRIPTOR_PRESENT  (0b1 << 47) 
/* available bit for OS */
#define SEGMENT_DEXCRIPTION_AVAILABLE  (0b1 << 52) 
/* 64-bit code (L set), else (L clear) */
#define SEGMENT_DESCRIPTOR_LONG  (0b1 << 53) 
/* D/B Flag */
#define SEGMENT_DESCRIPTOR_DEFAULT32_BIG  (0b1 << 54) 
/* G Flag (4 KiB Granularity if set) */
#define SEGMENT_DESCRIPTOR_4KiB_GRANULARITY  (0b1 << 55)

typedef struct
{    
    WORD wLimit;
    DWORD dwBase;
    BYTE bType;
    BYTE bFlag_S;
    BYTE bDPL;
    BYTE bFlag_P;
    BYTE bFlag_L;
    BYTE bFlag_DB; 
    BYTE bFlag_G;
    BYTE bAVL;
} SegmentDescriptor, *PSegmentDescriptor;

#define MakeSegmentDescriptor(wLimit, dwBase, bType, bFlag_S, bDPL, bFlag_P, bAVL, bFlag_DB, bFlag_G) \
( \
        ((QWORD)wLimit & 0xFFFFu) | /* [15:00] */ \
        ((QWORD)(dwBase & 0xFFFFFFu) << 16) | /* [39:16] */\
        ((QWORD)bType << 40) | /*  [43:40] */ \
        ((QWORD)bFlag_S << 44) |   /* [44] */ \
        ((QWORD)bDPL << 45) | /* [46:45] */ \
        ((QWORD)bFlag_P << 47) | /* [47] */ \
        ((QWORD)(wLimit & 0xFu) << 48) | /* [51:48] */ \
        ((QWORD)bAVL << 52) | /* [52] */ \
        ((QWORD)bFlag_L << 53) | /* [53] */ \
        ((QWORD)bFlag_DB << 54) | /* [54] */ \
        ((QWORD)bFlag_G << 55) | /* [55] */ \
        ((QWORD)(dwBase & 0xFF000000) << 56) /* [63:56] */ \
)

#define MakeSegmentSelector(bRPL, bFlag_TI, wIndex) (((WORD)wIndex << 3) | ((WORD)bFlag_TI << 2) | ((WORD)bRPL))

/* 段选择子 */
#define SEGMENT_CODE  (WORD)(0x1 << 3)
#define SEGMENT_DATA  (WORD)(0x2 << 3)
#define SEGMENT_VCOLOR (WORD)(0x3 << 3)
#define SEGMENT_VBLACKWHITE (WORD)(0x4 << 3)
#define SEGMENT_VTEXT (WORD)(0x5 << 3)
