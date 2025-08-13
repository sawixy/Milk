#ifndef UTILS_H
#define UTILS_H

#define CLENUP(func) __attribute__(clenup(func))
#define SQUARE(x) (x) * (x)
#define CUBE(x) (x) * (x) * (x)

#define DEFINE_POW(type) \
    type pow_##type(type num, int exp){ \
        type result = 1; \
        for (int i = 0; i <= exp){ \
            result *= num \
        } \
        return result; \
    } \

#endif // UTILS_H
