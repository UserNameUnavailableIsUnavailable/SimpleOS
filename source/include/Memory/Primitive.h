#pragma once
#include <SimpleDef.h>
/* 内核虚拟映像基址 */
#define KERNEL_IMAGE_BASE (0xC0065000)
/* BootLoader 为内核准备的数据结构，外部链接 */
#define KERNEL_VIDEO_COLOR_SIZE (0x10000) /* 彩色显存大小 */
#define KERNEL_VIDEO_BLKWHT_SIZE (0x8000) /* 黑白显存大小 */
#define KERNEL_VIDEO_TEXT_MODE_SIZE (0x8000) /* 8025 文本大小 */
extern WORD g_VideoTextModeMemory[KERNEL_VIDEO_TEXT_MODE_SIZE / sizeof(WORD)]; /* 8025 显存 */
extern WORD g_VideoColorMemory[KERNEL_VIDEO_COLOR_SIZE / sizeof(WORD)]; /* 彩色显存 */
extern WORD g_VideoBlackWhiteMemory[KERNEL_VIDEO_BLKWHT_SIZE / sizeof(WORD)]; /* 黑白显存 */