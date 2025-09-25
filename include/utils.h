#ifndef UTILS_H
#define UTILS_H

#define CLENUP(func) __attribute__(clenup(func))
#define SQUARE(x) (x) * (x)
#define CUBE(x) (x) * (x) * (x)

#define DEFINE_POW(type) \
    type pow_##type(type num, int exp){ \
        type result = 1; \
        for (int i = 0; i < exp; i++){ \
            result *= num; \
        } \
        return result; \
    } \

#define COUNT_ARGS(...) COUNT_ARGS_IMPL(__VA_ARGS__, 5,4,3,2,1,0)
#define COUNT_ARGS_IMPL(_1,_2,_3,_4,_5,N,...) N

#define FORMAT(...) format_wrapper(__VA_ARGS__)

extern char* format_wrapper(const char* fmt, ...);

#endif // UTILS_H
