#include <utils.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>

char* format(const char* fmt, int n, ...) {
    va_list args;
    va_start(args, n);
    
    int size = vsnprintf(NULL, 0, fmt, args) + 1;
    va_end(args);
    
    char* buf = malloc(size);
    if (!buf) return NULL;
    
    va_start(args, n);
    vsnprintf(buf, size, fmt, args);
    va_end(args);
    
    return buf;
}