#pragma once
#include <SimpleDef.h>
char* itoa(int value, char* pStr, int radix);
char* utoa(unsigned int value, char* pStr, int radix);
size_t strlen(const char* string);
char* strcpy(char* destination, const char* source);
char* strcat(char* destination, const char* source);
void* memset(void* destination, int nFill, size_t length);
void* memcpy(void* destination, const void* source, size_t length);
int strcmp(const char* p1, const char* p2);
int printf(LPCSTR lpcsFmt, ...);