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

typedef i64                 isize;
typedef u64                 usize;
#elif __SIZEOF_POINTER__ == 4
typedef i32                 isize;
typedef u32                 usize;
#else
    #error("Unsupported architecture")
#endif

typedef float f32;
typedef double f64;

typedef char* str;
typedef void* addr;

#endif // ALIASES_H
