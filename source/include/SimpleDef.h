#pragma once
typedef int BOOL;
#define TRUE (1)
#define FALSE (0)

typedef signed char CHAR;
typedef signed short SHORT;
typedef signed int INT;
typedef signed long LONG;
typedef signed long long LONGLONG;

typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef unsigned int UINT;
typedef unsigned long ULONG;
typedef unsigned long long ULONGLONG;

typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned int DWORD;
typedef unsigned long long QWORD;

typedef void *PVOID;
typedef char *PSTR;
typedef short *PSHORT;
typedef int *PINT;
typedef long *PLONG;
typedef long long *PLONGLONG;

typedef const void *PCVOID;
typedef const char *PCSTR;
typedef const short *PCSHORT;
typedef const int *PCINT;
typedef const long *PCLONG;
typedef const long long *PCLONGLONG;

typedef BYTE *PBYTE;
typedef WORD *PWORD;
typedef DWORD *PDWORD;
typedef QWORD *PQWORD;

#define MAKEWORD(bLow, bHigh) ( ((WORD)bHigh << 8) | (WORD)bLow )