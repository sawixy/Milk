#include <utils.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>

char* format_wrapper(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    char* result = NULL;
    if (vasprintf(&result, fmt, args) == -1) {
        va_end(args);
        return NULL;
    }
    va_end(args);
    return result;
}
