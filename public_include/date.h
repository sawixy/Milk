#pragma once
#include <time.h>
#include <sys/time.h>
#include <string.h>
#include <stdio.h>

typedef enum {
    TD_FMT_TIME,        // "23:59:59"
    TD_FMT_TIME_MS,     // "23:59:59.999"  
    TD_FMT_DATE,        // "2023-12-31"
    TD_FMT_DATETIME,    // "2023-12-31 23:59:59"
    TD_FMT_FULL,        // "2023-12-31 23:59:59.999"
    TD_FMT_CUSTOM
} TimeFormat;

extern void td_now(struct timeval* tv);
extern char* td_format(TimeFormat fmt, const char* custom_fmt);

#define td_time()      td_format(TD_FMT_TIME, NULL)
#define td_time_ms()   td_format(TD_FMT_TIME_MS, NULL)
#define td_date()      td_format(TD_FMT_DATE, NULL)
#define td_datetime()  td_format(TD_FMT_DATETIME, NULL)
#define td_full()      td_format(TD_FMT_FULL, NULL)
