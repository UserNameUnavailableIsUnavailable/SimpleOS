#ifndef IO_H
#define IO_H
#include "Simple/usr/include/SimpleDef.h"
void outb(WORD port, BYTE value);
BYTE inb(WORD port);
BYTE inw(WORD port);
#endif