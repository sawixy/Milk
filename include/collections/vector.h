#ifndef VECTOR_H
#define VECTOR_H

#include <aliases.h>
#include <stdlib.h>

#define ELEMENTS_IN_CHUNK 2048
#define CHUNKS 4096

typedef struct _vec_chunk {
    void **data;
} _vec_chunk;

typedef struct vec {
    _vec_chunk **chunks;  // chunks array
    u32 len;             // len (elements)
    u32 chunks_cap;      // chunks capacity (chunks)
} vec;

extern vec new_vec(u32 len);
extern int vec_set(vec* vector, u32 index, void* value);
extern void** vec_get(vec* vector, u32 index);
extern int reserve(vec* vector, u32 reserving_capacity);
extern void free_vec(vec* v);

#endif
