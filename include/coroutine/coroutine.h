#ifndef COROUTINE_H
#define COROUTINE_H

#include "../context_switch.h"
#include <stdarg.h>

#define STACK_SIZE 4096

typedef void (*func)(va_list);

typedef struct {
    Context ctx;
    int state;
    char stack[STACK_SIZE];
} Coroutine;

extern void start_coroutine(func fn, int n, ...);

#endif // COROUTINE_H
