#pragma once

#include <SimpleDef.h>
#include <Synchronization/SpinLock.h>

/* FAT32 BPB 扇区 */
typedef __declspec(align(512)) struct __FAT32_BPB
{
    BYTE BS_jmpBoot[3]; /* 0 ~ 2 */
    BYTE BS_OEMName[5]; /* 3 ~ 10 */
    WORD BPB_BytsPersec; /* 11 ~ 12 */
    BYTE BPB_SecPerClus; /* 13 */
    WORD BPB_RsvdSecCnt; /* 14 ~ 15 */
    BYTE BPB_NumFATs; /* 16 */
    WORD BPB_RootEntCnt; /* 17 ~ 18 */
    WORD TotSec16; /* 19 ~ 20 */
    BYTE BPB_Media; /* 21 */
    WORD BPB_FATSz16; /* 22 ~ 23 */
    WORD BPB_SecPerTrk; /* 24 ~ 25 */
    WORD BPB_NumHeads; /* 26 ~ 27 */
    DWORD BPB_HiddSec; /* 28 ~ 31 */
    DWORD BPB_TotSec32; /* 32 ~ 35 */
    /* FAT32 EBPB */
    DWORD BPB_FATSz32; /* 36 ~ 39 */
    WORD BPB_ExtFlags; /* 40 ~ 41 */
    WORD BPB_FSVer; /* 42 ~ 43 */
    WORD BPB_RootClus; /* 44 ~ 47 */
    WORD BPB_FSInfo; /* 48 ~ 49 */
    WORD BPB_BkBootSec; /* 50 ~ 51 */
    BYTE BPB_Reserved[12]; /* 52 ~ 63 */
    BYTE BS_DrvNum; /* 64 */
    BYTE BS_Reserved1; /* 65 */
    BYTE BS_BootSig; /* 66 */
    DWORD BS_VolID; /* 67 ~ 70 */
    DWORD BS_VolLab; /* 71 ~ 81 */
    BYTE BS_FilSysType[8]; /* 82 ~ 89 */
    BYTE BS_MBR; /* 90 ~ 509 */
    WORD Signature_word; /* 510 ~ 511, must be 0x55 0xAA */
} FAT32_BPB;

typedef struct __FAT32_DIR
{
    BYTE DIR_Name[11];
    BYTE DIR_Attr;
    BYTE DIR_NTRes;
    BYTE DIR_CrtTimeTenth;
    WORD DIR_CrtTime;
    WORD DIR_CrtDate;
    WORD DIR_LstAccDate;
    WORD DIR_FstClusHI;
    WORD DIR_WrtTime;
    WORD DIR_WrtDate;
    WORD DIR_FstClusLO;
    DWORD DIR_FileSize;
} FAT32_DIR;

typedef struct __FileControlBlock
{
    LPSTR lpszPath; /* 文件路径 */
    DWORD dwFirstCluster; /* 文件首簇的簇号 */
    DWORD dwFileSize; /* 文件大小 */
    SpinLock kFileLock; /* 文件锁 */
} FileControlBlock, *LPFileControlBlock;

extern FileControlBlock g_FCBLIST; /* FCB 列表，头结点为根目录 */
