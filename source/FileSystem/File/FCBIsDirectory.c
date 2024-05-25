#include <FileSystem/FAT32.h>

BOOL FCBIsDirectory(LPFileControlBlock lpFCB)
{
    return (lpFCB->dwFileType & FILE_DIRECTORY) ? TRUE : FALSE;
}