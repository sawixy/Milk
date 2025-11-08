#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <openssl/sha.h>
#include "vec.h"
#include "aliases.h"

#define MIN_HM_CAPACITY 64
#define MIN_BUCKET_SIZE 64

static size_t hash_to_size(const u8 hash[SHA256_DIGEST_LENGTH]) {
    size_t result = 0;
    memcpy(&result, hash, sizeof(result));
    return result;
}

#ifdef STR_HASH
size_t hm_str_hash(char *str) {
    u8 hash[SHA256_DIGEST_LENGTH];
    SHA256((const u8*)str, strlen(str), hash);
    return hash_to_size(hash);
}

i32 hm_str_cmp(i8* a, i8* b) {
    return strcmp((const char*)a, (const char*)b) == 0;
}
#endif

#ifdef INT_HASH
/* INT_HASH for integral/usize keys: kits vey is size_t and alue is used directly as hash */
size_t hm_int_hash(size_t value) {
    return value;
}

i32 hm_int_cmp(size_t a, size_t b) {
    return a == b;
}
#endif

#define DECLARE_HASHMAP(K, V) \
    typedef size_t (*hash_fn_t_##K##_##V)(K); \
    typedef i32    (*cmp_fn_t_##K##_##V)(K, K); \
    typedef struct hm_entry_##K##_##V { K key; V value; } hm_entry_##K##_##V; \
    DEFINE_VEC(hm_entry_##K##_##V) \
    typedef struct hm_bucket_##K##_##V { vhm_entry_##K##_##V entries; } hm_bucket_##K##_##V; \
    DEFINE_VEC(hm_bucket_##K##_##V) \
    typedef struct hm_##K##_##V { \
        vhm_bucket_##K##_##V buckets; \
        hash_fn_t_##K##_##V hash_fn; \
        cmp_fn_t_##K##_##V cmp_fn; \
        size_t size; \
    } hm_##K##_##V; \
    \
    extern hm_##K##_##V hm_##K##_##V##_new(hash_fn_t_##K##_##V hash_fn, cmp_fn_t_##K##_##V cmp_fn); \
    extern void hm_##K##_##V##_resize(hm_##K##_##V* hm, size_t new_capacity); \
    extern void hm_##K##_##V##_set(hm_##K##_##V* hm, K key, V value); \
    extern V* hm_##K##_##V##_get(hm_##K##_##V* hm, K key); \
    extern i32 hm_##K##_##V##_remove(hm_##K##_##V* hm, K key); \
    extern void hm_##K##_##V##_free(hm_##K##_##V* hm); \
    \

#define DEFINE_HASHMAP(K, V) \
    typedef size_t (*hash_fn_t_##K##_##V)(K); \
    typedef i32    (*cmp_fn_t_##K##_##V)(K, K); \
    typedef struct hm_entry_##K##_##V { K key; V value; } hm_entry_##K##_##V; \
    DEFINE_VEC(hm_entry_##K##_##V) \
    typedef struct hm_bucket_##K##_##V { vhm_entry_##K##_##V entries; } hm_bucket_##K##_##V; \
    DEFINE_VEC(hm_bucket_##K##_##V) \
    typedef struct hm_##K##_##V { \
        vhm_bucket_##K##_##V buckets; \
        hash_fn_t_##K##_##V hash_fn; \
        cmp_fn_t_##K##_##V cmp_fn; \
        size_t size; \
    } hm_##K##_##V; \
    \
    /* create */ \
    hm_##K##_##V hm_##K##_##V##_new(hash_fn_t_##K##_##V hash_fn, cmp_fn_t_##K##_##V cmp_fn) { \
        hm_##K##_##V hm; \
        hm.hash_fn = hash_fn; \
        hm.cmp_fn = cmp_fn; \
        hm.size = 0; \
        hm.buckets = vhm_bucket_##K##_##V##_new(MIN_HM_CAPACITY); \
        for (size_t i = 0; i < MIN_HM_CAPACITY; ++i) { \
            hm_bucket_##K##_##V bucket; \
            bucket.entries = vhm_entry_##K##_##V##_new(0); \
            vhm_entry_##K##_##V##_reserve(&bucket.entries, MIN_BUCKET_SIZE); \
            vhm_bucket_##K##_##V##_push_back(&hm.buckets, bucket); \
        } \
        return hm; \
    } \
    \
    /* internal: rehash into new_buckets */ \
    static void hm_##K##_##V##_rehash_into(hm_##K##_##V* hm, vhm_bucket_##K##_##V* new_buckets) { \
        size_t new_cap = new_buckets->len; \
        for (size_t i = 0; i < hm->buckets.len; ++i) { \
            hm_bucket_##K##_##V* old_bucket = vhm_bucket_##K##_##V##_get(&hm->buckets, i); \
            for (size_t j = 0; j < old_bucket->entries.len; ++j) { \
                hm_entry_##K##_##V* e = vhm_entry_##K##_##V##_get(&old_bucket->entries, j); \
                size_t idx = hm->hash_fn(e->key) % new_cap; \
                hm_bucket_##K##_##V* nb = vhm_bucket_##K##_##V##_get(new_buckets, idx); \
                vhm_entry_##K##_##V##_push_back(&nb->entries, *e); \
            } \
            vhm_entry_##K##_##V##_free(&old_bucket->entries); \
        } \
    } \
    \
    /* resize */ \
    void hm_##K##_##V##_resize(hm_##K##_##V* hm, size_t new_capacity) { \
        if (new_capacity < MIN_HM_CAPACITY) new_capacity = MIN_HM_CAPACITY; \
        vhm_bucket_##K##_##V new_buckets = vhm_bucket_##K##_##V##_new(new_capacity); \
        for (size_t i = 0; i < new_capacity; ++i) { \
            hm_bucket_##K##_##V bucket; \
            bucket.entries = vhm_entry_##K##_##V##_new(0); \
            vhm_entry_##K##_##V##_reserve(&bucket.entries, MIN_BUCKET_SIZE); \
            vhm_bucket_##K##_##V##_push_back(&new_buckets, bucket); \
        } \
        hm_##K##_##V##_rehash_into(hm, &new_buckets); \
        vhm_bucket_##K##_##V##_free(&hm->buckets); \
        hm->buckets = new_buckets; \
    } \
    \
    /* set */ \
    void hm_##K##_##V##_set(hm_##K##_##V* hm, K key, V value) { \
        if (hm->size >= (hm->buckets.len * 3) / 4) { \
            hm_##K##_##V##_resize(hm, hm->buckets.len * 2); \
        } \
        size_t idx = hm->hash_fn(key) % hm->buckets.len; \
        hm_bucket_##K##_##V* bucket = vhm_bucket_##K##_##V##_get(&hm->buckets, idx); \
        for (size_t i = 0; i < bucket->entries.len; ++i) { \
            hm_entry_##K##_##V* e = vhm_entry_##K##_##V##_get(&bucket->entries, i); \
            if (hm->cmp_fn(e->key, key)) { e->value = value; return; } \
        } \
        hm_entry_##K##_##V entry = { .key = key, .value = value }; \
        vhm_entry_##K##_##V##_push_back(&bucket->entries, entry); \
        hm->size++; \
    } \
    \
    /* get */ \
    V* hm_##K##_##V##_get(hm_##K##_##V* hm, K key) { \
        if (hm->buckets.len == 0) return NULL; \
        size_t idx = hm->hash_fn(key) % hm->buckets.len; \
        hm_bucket_##K##_##V* bucket = vhm_bucket_##K##_##V##_get(&hm->buckets, idx); \
        for (size_t i = 0; i < bucket->entries.len; ++i) { \
            hm_entry_##K##_##V* e = vhm_entry_##K##_##V##_get(&bucket->entries, i); \
            if (hm->cmp_fn(e->key, key)) return &e->value; \
        } \
        return NULL; \
    } \
    \
    /* remove */ \
    i32 hm_##K##_##V##_remove(hm_##K##_##V* hm, K key) { \
        if (hm->buckets.len == 0) return 0; \
        size_t idx = hm->hash_fn(key) % hm->buckets.len; \
        hm_bucket_##K##_##V* bucket = vhm_bucket_##K##_##V##_get(&hm->buckets, idx); \
        for (size_t i = 0; i < bucket->entries.len; ++i) { \
            hm_entry_##K##_##V* e = vhm_entry_##K##_##V##_get(&bucket->entries, i); \
            if (hm->cmp_fn(e->key, key)) { vhm_entry_##K##_##V##_pop(&bucket->entries, i); hm->size--; return 1; } \
        } \
        return 0; \
    } \
    \
    /* free */ \
    void hm_##K##_##V##_free(hm_##K##_##V* hm) { \
        for (size_t i = 0; i < hm->buckets.len; ++i) { \
            hm_bucket_##K##_##V* bucket = vhm_bucket_##K##_##V##_get(&hm->buckets, i); \
            vhm_entry_##K##_##V##_free(&bucket->entries); \
        } \
        vhm_bucket_##K##_##V##_free(&hm->buckets); \
        hm->size = 0; \
    }

#endif /* HASHMAP_H */
