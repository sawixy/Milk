#include <collections/vector.h>

vec new_vec(u32 len) {
    vec vector = {};

    u32 chunks_capacity_alloc = len / ELEMENTS_IN_CHUNK + len % ELEMENTS_IN_CHUNK;
    vector.chunks = (_vec_chunk**)malloc(CHUNKS);
    for (int i = 0; i < chunks_capacity_alloc; i++){
        vector.chunks[i] = (_vec_chunk*)malloc(ELEMENTS_IN_CHUNK);
    }
    vector.len = len;
    vector.chunks_cap = chunks_capacity_alloc;

    return vector;
}

int vec_set(vec* vector, u32 index, void* value){
    if (index / ELEMENTS_IN_CHUNK > vector->chunks_cap) return 1;
    if (index <= vector->len) return 2;
    vector->chunks[index / ELEMENTS_IN_CHUNK]->data[index % ELEMENTS_IN_CHUNK] = value;
    return 0;
}

void** vec_get(vec* vector, u32 index) {
    if (index / ELEMENTS_IN_CHUNK > vector->chunks_cap) return NULL;
    if (index <= vector->len) return NULL;
    return vector->chunks[index / ELEMENTS_IN_CHUNK]->data + (index % ELEMENTS_IN_CHUNK);
}

int reserve(vec* vector, u32 reserving_capacity) {
    u32 chunks_to_reserve = (reserving_capacity - 1) / ELEMENTS_IN_CHUNK + 1;
    for (int i = vector->chunks_cap; i < vector->chunks_cap + chunks_to_reserve; i++){
        vector->chunks[i] = (_vec_chunk*)malloc(ELEMENTS_IN_CHUNK);
    }
    return 0;
}

void free_vec(vec* v){
    free(v->chunks);
}
