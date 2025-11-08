#ifndef VEC_H
#define VEC_H

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include <milk/aliases.h>

#define MAX_CHUNKS 65536
#define ELEMENT_IN_CHUNK 256
#define MIN_CAPACITY 16

#define DEFINE_VEC(T) \
    typedef struct v##T##_chunk { \
        size_t bitmap; \
        T* data; \
    } v##T##_chunk; \
    \
    typedef struct v##T { \
        v##T##_chunk* chunks; \
        int len; \
        int capacity; \
    } v##T; \
    \
    static inline int v##T##_elements_to_chunks(int elements) { \
        if (elements <= 0) return 0; \
        return (elements + ELEMENT_IN_CHUNK - 1) / ELEMENT_IN_CHUNK; \
    } \
    \
    int v##T##_reserve(v##T* v, int reserved_elements); \
    void v##T##_free(v##T* v); \
    \
    v##T v##T##_new(int len) { \
        v##T v; \
        v.len = len > 0 ? len : 0; \
        v.chunks = (v##T##_chunk*)malloc(sizeof(v##T##_chunk) * MAX_CHUNKS); \
        if (!v.chunks) { v.chunks = NULL; v.len = 0; v.capacity = 0; return v; } \
        for (int i = 0; i < MAX_CHUNKS; ++i) { v.chunks[i].data = NULL; v.chunks[i].bitmap = 0; } \
        int req_chunks = v##T##_elements_to_chunks((v.len > 0) ? v.len : (MIN_CAPACITY * ELEMENT_IN_CHUNK)); \
        if (req_chunks < MIN_CAPACITY) req_chunks = MIN_CAPACITY; \
        if (req_chunks > MAX_CHUNKS) req_chunks = MAX_CHUNKS; \
        v.capacity = req_chunks; \
        for (int i = 0; i < v.capacity; ++i) { \
            v.chunks[i].data = (T*)malloc(sizeof(T) * ELEMENT_IN_CHUNK); \
            if (!v.chunks[i].data) { \
                for (int j = 0; j < i; ++j) { free(v.chunks[j].data); v.chunks[j].data = NULL; } \
                free(v.chunks); v.chunks = NULL; v.len = 0; v.capacity = 0; \
                return v; \
            } \
        } \
        return v; \
    } \
    \
    T* v##T##_get(v##T* v, int index) { \
        if (!v || index < 0 || index >= v->len) return NULL; \
        int chunk = index / ELEMENT_IN_CHUNK; \
        int offset = index % ELEMENT_IN_CHUNK; \
        if (chunk >= v->capacity) return NULL; \
        return &v->chunks[chunk].data[offset]; \
    } \
    \
    int v##T##_set(v##T* v, int index, T value) { \
        if (!v || index < 0 || index >= v->len) return 1; \
        int chunk = index / ELEMENT_IN_CHUNK; \
        int offset = index % ELEMENT_IN_CHUNK; \
        if (chunk >= v->capacity || v->chunks[chunk].data == NULL) return 1; \
        v->chunks[chunk].data[offset] = value; \
        return 0; \
    } \
    \
    int v##T##_shrink_to_fit(v##T* v) { \
        if (!v) return 1; \
        int needed_chunks = v##T##_elements_to_chunks(v->len); \
        if (v->len == 0) needed_chunks = 0; \
        for (int i = needed_chunks; i < v->capacity; ++i) { if (v->chunks[i].data) { free(v->chunks[i].data); v->chunks[i].data = NULL; } v->chunks[i].bitmap = 0; } \
        v->capacity = needed_chunks; \
        return 0; \
    } \
    \
    int v##T##_reserve(v##T* v, int reserved_elements) { \
        if (!v || reserved_elements < 0) return 1; \
        int required_chunks = v##T##_elements_to_chunks(reserved_elements); \
        if (required_chunks < MIN_CAPACITY) required_chunks = MIN_CAPACITY; \
        if (required_chunks > MAX_CHUNKS) return 1; \
        if (required_chunks <= v->capacity) return 0; \
        for (int i = v->capacity; i < required_chunks; ++i) { \
            v->chunks[i].data = (T*)malloc(sizeof(T) * ELEMENT_IN_CHUNK); \
            if (!v->chunks[i].data) { \
                for (int j = v->capacity; j < i; ++j) { free(v->chunks[j].data); v->chunks[j].data = NULL; } \
                return 1; \
            } \
            v->chunks[i].bitmap = 0; \
        } \
        v->capacity = required_chunks; \
        return 0; \
    } \
    \
    int v##T##_push_back(v##T* v, T value) { \
        if (!v) return 1; \
        if (v->len >= v->capacity * ELEMENT_IN_CHUNK) { \
            int new_elems = (v->capacity > 0 ? v->capacity * 2 * ELEMENT_IN_CHUNK : MIN_CAPACITY * ELEMENT_IN_CHUNK); \
            if (new_elems / ELEMENT_IN_CHUNK > MAX_CHUNKS) return 1; \
            if (v##T##_reserve(v, new_elems)) return 1; \
        } \
        int idx = v->len; \
        int chunk = idx / ELEMENT_IN_CHUNK; \
        int offset = idx % ELEMENT_IN_CHUNK; \
        if (chunk >= v->capacity || v->chunks[chunk].data == NULL) return 1; \
        v->chunks[chunk].data[offset] = value; \
        v->len += 1; \
        return 0; \
    } \
    \
    int v##T##_push_front(v##T* v, T value) { \
        if (!v) return 1; \
        if (v->len >= v->capacity * ELEMENT_IN_CHUNK) { \
            int new_elems = (v->capacity > 0 ? v->capacity * 2 * ELEMENT_IN_CHUNK : MIN_CAPACITY * ELEMENT_IN_CHUNK); \
            if (new_elems / ELEMENT_IN_CHUNK > MAX_CHUNKS) return 1; \
            if (v##T##_reserve(v, new_elems)) return 1; \
        } \
        for (int i = v->len; i > 0; --i) { \
            int dst_chunk = i / ELEMENT_IN_CHUNK; int dst_off = i % ELEMENT_IN_CHUNK; \
            int src_chunk = (i-1) / ELEMENT_IN_CHUNK; int src_off = (i-1) % ELEMENT_IN_CHUNK; \
            if (dst_chunk >= v->capacity || src_chunk >= v->capacity) return 1; \
            v->chunks[dst_chunk].data[dst_off] = v->chunks[src_chunk].data[src_off]; \
        } \
        if (v->capacity == 0) return 1; \
        v->chunks[0].data[0] = value; \
        v->len += 1; \
        return 0; \
    } \
    \
    int v##T##_insert(v##T* v, int index, T value) { \
        if (!v || index < 0 || index > v->len) return 1; \
        if (v->len >= v->capacity * ELEMENT_IN_CHUNK) { \
            int new_elems = (v->capacity > 0 ? v->capacity * 2 * ELEMENT_IN_CHUNK : MIN_CAPACITY * ELEMENT_IN_CHUNK); \
            if (new_elems / ELEMENT_IN_CHUNK > MAX_CHUNKS) return 1; \
            if (v##T##_reserve(v, new_elems)) return 1; \
        } \
        for (int i = v->len; i > index; --i) { \
            int dst_chunk = i / ELEMENT_IN_CHUNK; int dst_off = i % ELEMENT_IN_CHUNK; \
            int src_chunk = (i-1) / ELEMENT_IN_CHUNK; int src_off = (i-1) % ELEMENT_IN_CHUNK; \
            if (dst_chunk >= v->capacity || src_chunk >= v->capacity) return 1; \
            v->chunks[dst_chunk].data[dst_off] = v->chunks[src_chunk].data[src_off]; \
        } \
        int chunk = index / ELEMENT_IN_CHUNK; int offset = index % ELEMENT_IN_CHUNK; \
        if (chunk >= v->capacity) return 1; \
        v->chunks[chunk].data[offset] = value; \
        v->len += 1; \
        return 0; \
    } \
    \
    v##T v##T##_slice(v##T* v, int start, int end) { \
        v##T new_vec = v##T##_new(0); \
        if (!v || start < 0 || end < 0 || start >= end || start >= v->len || end > v->len) return new_vec; \
        int slice_len = end - start; \
        if (v##T##_reserve(&new_vec, slice_len)) return new_vec; \
        for (int i = start; i < end; ++i) { int c = i / ELEMENT_IN_CHUNK; int o = i % ELEMENT_IN_CHUNK; if (c >= v->capacity) continue; if (v##T##_push_back(&new_vec, v->chunks[c].data[o])) { v##T##_free(&new_vec); return new_vec; } } \
        return new_vec; \
    } \
    \
    int v##T##_pop(v##T* v, int index) { \
        if (!v || index < 0 || index >= v->len) return 1; \
        for (int i = index; i < v->len - 1; ++i) { \
            int dst_chunk = i / ELEMENT_IN_CHUNK; int dst_off = i % ELEMENT_IN_CHUNK; \
            int src_chunk = (i+1) / ELEMENT_IN_CHUNK; int src_off = (i+1) % ELEMENT_IN_CHUNK; \
            if (dst_chunk >= v->capacity || src_chunk >= v->capacity) return 1; \
            v->chunks[dst_chunk].data[dst_off] = v->chunks[src_chunk].data[src_off]; \
        } \
        v->len -= 1; \
        return 0; \
    } \
    \
    void v##T##_free(v##T* v) { \
        if (!v) return; \
        if (v->chunks) { for (int i = 0; i < v->capacity; ++i) { if (v->chunks[i].data) { free(v->chunks[i].data); v->chunks[i].data = NULL; } } free(v->chunks); v->chunks = NULL; } \
        v->len = 0; v->capacity = 0; \
    }

#define DECLARE_VEC(T) \
    typedef struct v##T##_chunk { \
        size_t bitmap; \
        T* data; \
    } v##T##_chunk; \
    \
    typedef struct v##T { \
        v##T##_chunk* chunks; \
        int len; \
        int capacity; \
    } v##T; \
     \
    extern int v##T##_reserve(v##T* v, int reserved_elements); \
    extern void v##T##_free(v##T* v); \
    extern v##T v##T##_new(int len); \
    extern T* v##T##_get(v##T* v, int index); \
    extern int v##T##_set(v##T* v, int index, T value); \
    extern int v##T##_shrink_to_fit(v##T* v); \
    extern int v##T##_push_back(v##T* v, T value); \
    extern int v##T##_push_front(v##T* v, T value); \
    extern int v##T##_insert(v##T* v, int index, T value); \
    extern v##T v##T##_slice(v##T* v, int start, int end); \
    extern int v##T##_pop(v##T* v, int index); \

#define FOR_EACH(T, vector, block) \
    do { \
        for (int i = 0; i < (vector).len; i++) { \
            T* item = v##T##_get(&(vector), i); \
            block \
        } \
    } while (0)

#endif /* VEC_H */