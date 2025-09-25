#ifndef LOG_H
#define LOG_H

#include "ansi.h"
#include "date.h"
#include "panic.h"

#include <stdio.h>

#define LOG_BASE(d, color, level, fmt, ...) \
    fprintf(d, "%s " STYLE(color BOLD level RESET) " " fmt "\n", \
           td_full(), ##__VA_ARGS__)

#define LOG_OK(fmt, ...)    LOG_BASE(stderr, GREEN,  "[OK]   ", fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...)  LOG_BASE(stdout, WHITE,  "[INFO] ",  fmt, ##__VA_ARGS__)
#define LOG_WARN(fmt, ...)  LOG_BASE(stdout, YELLOW, "[WARN] ",  fmt, ##__VA_ARGS__)
#define LOG_ERROR(fmt, ...) LOG_BASE(stderr, RED,    "[ERROR]", fmt, ##__VA_ARGS__)
#define LOG_FATAL(fmt, ...) LOG_BASE(stderr, RED UNDERLINE, "[FATAL]", fmt, ##__VA_ARGS__); panic("")

#endif // LOG_H
