#include <date.h>

void td_now(struct timeval* tv) {
    gettimeofday(tv, NULL);
}

char* td_format(TimeFormat fmt, const char* custom_fmt) {
    static char buffer[64];
    struct timeval tv;
    struct tm *tm;
    
    td_now(&tv);
    tm = localtime(&tv.tv_sec);
    
    switch(fmt) {
        case TD_FMT_TIME:
            strftime(buffer, sizeof(buffer), "%H:%M:%S", tm);
            break;
        case TD_FMT_TIME_MS:
            snprintf(buffer, sizeof(buffer), "%02d:%02d:%02d.%03d",
                    tm->tm_hour, tm->tm_min, tm->tm_sec, (int)(tv.tv_usec/1000));
            break;
        case TD_FMT_DATE:
            strftime(buffer, sizeof(buffer), "%Y-%m-%d", tm);
            break;
        case TD_FMT_DATETIME:
            strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm);
            break;
        case TD_FMT_FULL:
            snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d %02d:%02d:%02d.%03d",
                    tm->tm_year + 1900, tm->tm_mon + 1, tm->tm_mday,
                    tm->tm_hour, tm->tm_min, tm->tm_sec, (int)(tv.tv_usec/1000));
            break;
        case TD_FMT_CUSTOM:
            strftime(buffer, sizeof(buffer), custom_fmt, tm);
            break;
        default:
            buffer[0] = '\0';
    }
    
    return buffer;
}
