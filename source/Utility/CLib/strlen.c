#include <SimpleDef.h>
size_t strlen(const char* string)
{
    const char* sentinel = string;
    while (*(sentinel) != '\0')
        sentinel++;
    return sentinel - string;
}