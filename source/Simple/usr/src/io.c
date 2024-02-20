#include "Simple/usr/include/io.h"
void outb(WORD port, BYTE value) 
{
    asm volatile ("outb %1, %0" : : "dN" (port), "a" (value));
}

BYTE inb(WORD port) 
{
    BYTE ret;
    asm volatile("inb %1, %0" : "=a" (ret) : "dN" (port));
    return ret;
}

BYTE inw(WORD port) 
{
    WORD ret;
    asm volatile ("inw %1, %0" : "=a" (ret) : "dN" (port));
    return ret;
}