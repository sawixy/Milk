#include <milk/vec.h>
#include <milk/aliases.h>

typedef struct vec_chunk{
    void* data;
} vec_chunk;

typedef struct vec{
    vec_chunk* chunks;
    u32 len;
    u32 chunks_capacity;
} vec;

/**
 * @brief new_vec
 */
vec new_vec(){}