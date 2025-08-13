#ifndef VEC_H
#define VEC_H

#include <stdlib.h>

#define DEFINE_VEC(T) \
    typedef struct v##T{ \
        T* data; \
        int len; \
        int capacity; \
    } v##T; \
     \
    v##T v##T##_new(int capacity){ \
        v##T v; \
        v.data = (T*)malloc(sizeof(T) * capacity * 2); \
        v.len = capacity; \
        v.capacity = capacity*2; \
        return v; \
    } \
     \
    __attribute__((always_inline)) T* v##T##_get(v##T* v, int index){ \
        return &v->data[index]; \
    } \
     \
    __attribute__((always_inline)) int v##T##_set(v##T* v, int index, T value){ \
        if (index >= v->len) return 1; \
         v->data[index] = value; \
         return 0; \
     } \
     \
    int v##T##_update_capacity(v##T* v){ \
        if ((float)v->capacity*0.75 <= (float)v->len){ \
            if (!(v->data = (T*)realloc(v->data, sizeof(T) * (v->capacity *= 2)))){ \
                return 1; \
            } \
        } \
        return 0; \
    } \
     \
    int v##T##_shrink_to_fit(v##T* v){ \
        v->capacity = (int)((float)v->len / 0.75f); \
        if ((v->data = (T*)realloc(v->data, sizeof(T) * v->capacity)) == NULL){ \
            return 1; \
        } \
        return 0; \
    } \
     \
    int v##T##_reserve(v##T* v, int reserved){ \
        v->capacity += reserved; \
        if ((v->data = (T*)realloc(v->data, sizeof(T) * v->capacity)) == NULL){ \
            return 1; \
        } \
        return 0; \
    } \
     \
    int v##T##_push_back(v##T* v, T value){ \
        if (v##T##_update_capacity(v)) \
            return 1; \
        v->data[v->len] = value; \
        v->len++; \
        return 0; \
    } \
     \
    int v##T##_push_front(v##T* v, T value){ \
        if (v##T##_update_capacity(v)) \
            return 1; \
        for (int i = 0; i < v->len; i++) \
            v->data[i+1] = v->data[i]; \
        v->data[0] = value; \
        v->len++; \
        return 0; \
    } \
     \
    int v##T##_insert(v##T* v, int index, T value){ \
        if (index >= v->len) \
            return 1; \
        if (v##T##_update_capacity(v)) \
            return 1; \
        for (int i = index; i < v->len; i++){ \
            v->data[i+1] = v->data[i]; \
        } \
        v->data[index] = value; \
        v->len++; \
        return 0; \
    } \
     \
    v##T v##T##_slice(v##T v, int start, int end){ \
        v##T slice = v##T##_new(end-start); \
        for (int i = start; i < v.len || i < end; i++){ \
            v##T##_set(&slice, i-start, v.data[i]); \
        } \
        return slice; \
    } \
     \
    int v##T##_pop(v##T* v, int index){ \
        if (index >= v->len) return 1; \
        for (int i = index; i < v->len; i++) \
            v->data[i] = v->data[i+1]; \
        v->len--; \
        return 0; \
    } \
     \
    void v##T##_free(v##T* v){ \
        v->len = 0; \
        v->capacity = 0; \
        free(v->data); \
        v->data = NULL; \
    } \
     \

#define CLEANUP_VEC(T, name) \
    __attribute__((cleanup(v##T##_free))) v##T name

#endif // VEC_H
