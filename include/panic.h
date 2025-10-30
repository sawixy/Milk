#ifndef PANIC_H
#define PANIC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>

#define panic(...) \
    do { \
        fprintf(stderr, "Panic at %s:%d (%s) ", __FILE__, __LINE__, __func__); \
        fprintf(stderr, __VA_ARGS__); \
        fprintf(stderr, "\n"); \
        raise(SIGTERM); \
    } while (0) \

#endif // PANIC_H
