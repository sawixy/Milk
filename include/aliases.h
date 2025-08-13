#ifndef ALIASES_H
#define ALIASES_H

typedef char                i8;
typedef unsigned char       u8;

typedef short               i16;
typedef unsigned short      u16;

typedef int                 i32;
typedef unsigned int        u32;

#if __SIZEOF_POINTER__ == 8
typedef long long           i64;
typedef unsigned long long  u64;

typedef size                i64;
typedef usize               u64;
#elif __SIZEOF_POINTER__ == 4
typedef size                i32;
typedef usize               u32;
#else
    #error("Unsupported architecture")
#endif



#endif // ALIASES_H
