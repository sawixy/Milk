#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <openssl/sha.h>
#include "macro_vec.h"
#include "../aliases.h"

#define MIN_HM_CAPACITY 64
#define MIN_BUCKET_SIZE 64

extern size_t hash_to_size(const u8 hash[SHA256_DIGEST_LENGTH]);
extern size_t hm_str_hash(char *str);
extern i32 hm_str_cmp(i8* a, i8* b);
extern size_t hm_int_hash(size_t value);
extern i32 hm_int_cmp(size_t a, size_t b);

#define DECLARE_HASHMAP(K, V) \
    typedef size_t (*hash_fn_t_##K##_##V)(K); \
    typedef i32    (*cmp_fn_t_##K##_##V)(K, K); \
    typedef struct hm_entry_##K##_##V { K key; V value; } hm_entry_##K##_##V; \
    DECLARE_VEC(hm_entry_##K##_##V) \
    typedef struct hm_bucket_##K##_##V { vhm_entry_##K##_##V entries; } hm_bucket_##K##_##V; \
    DECLARE_VEC(hm_bucket_##K##_##V) \
    typedef struct hm_##K##_##V { \
        vhm_bucket_##K##_##V buckets; \
        hash_fn_t_##K##_##V hash_fn; \
        cmp_fn_t_##K##_##V cmp_fn; \
        size_t size; \
    } hm_##K##_##V; \
    \
    extern hm_##K##_##V hm_##K##_##V##_new(hash_fn_t_##K##_##V hash_fn, cmp_fn_t_##K##_##V cmp_fn); \
    extern int hm_##K##_##V##_resize(hm_##K##_##V* hm, size_t new_capacity); \
    extern void hm_##K##_##V##_set(hm_##K##_##V* hm, K key, V value); \
    extern V* hm_##K##_##V##_get(hm_##K##_##V* hm, K key); \
    extern i32 hm_##K##_##V##_remove(hm_##K##_##V* hm, K key); \
    extern void hm_##K##_##V##_free(hm_##K##_##V* hm); \
    \

#define DEFINE_HASHMAP(K, V) \
    DEFINE_VEC(hm_entry_##K##_##V) \
    DEFINE_VEC(hm_bucket_##K##_##V) \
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
            vhm_bucket_##K##_##V##_set(&hm.buckets, i, bucket); \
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
    int hm_##K##_##V##_resize(hm_##K##_##V* hm, size_t new_capacity) { \
        if (new_capacity < MIN_HM_CAPACITY) new_capacity = MIN_HM_CAPACITY; \
        vhm_bucket_##K##_##V new_buckets = vhm_bucket_##K##_##V##_new(new_capacity); \
        for (size_t i = 0; i < new_capacity; ++i) { \
            hm_bucket_##K##_##V bucket; \
            bucket.entries = vhm_entry_##K##_##V##_new(0); \
            if (vhm_entry_##K##_##V##_reserve(&bucket.entries, MIN_BUCKET_SIZE)) { return 1; } \
            vhm_bucket_##K##_##V##_push_back(&new_buckets, bucket); \
        } \
        hm_##K##_##V##_rehash_into(hm, &new_buckets); \
        vhm_bucket_##K##_##V##_free(&hm->buckets); \
        hm->buckets = new_buckets; \
    } \
    \
    /* set */ \
    void hm_##K##_##V##_set(hm_##K##_##V* hm, K key, V value) { \
        LOG_INFO("Resizing if not enough"); \
        if (hm->size >= (hm->buckets.len * 3) / 4) { \
            hm_##K##_##V##_resize(hm, hm->buckets.len * 2); \
        } \
        LOG_INFO("Getting index"); \
        size_t idx = hm->hash_fn(key) % hm->buckets.len; \
        LOG_INFO("Getting bucket"); \
        hm_bucket_##K##_##V* bucket = vhm_bucket_##K##_##V##_get(&hm->buckets, idx); \
        LOG_INFO("bucket: %d, len: %d", idx, bucket->entries.len); \
        if (!bucket){ \
            return; \
        } \
        LOG_INFO("Iterating in bucket"); \
        for (size_t i = 0; i < bucket->entries.len; ++i) { \
            LOG_INFO("\tGetting value"); \
            hm_entry_##K##_##V* e = vhm_entry_##K##_##V##_get(&bucket->entries, i); \
            LOG_INFO("Checking key"); \
            if (hm->cmp_fn(e->key, key)) { e->value = value; return; } \
        } \
        LOG_INFO("Getting entry"); \
        hm_entry_##K##_##V entry = { .key = key, .value = value }; \
        LOG_INFO("push to vector"); \
        vhm_entry_##K##_##V##_push_back(&bucket->entries, entry); \
        LOG_INFO("pushed to vector"); \
        hm->size++; \
        LOG_INFO("Len: %d", bucket->entries.len); \
    } \
    \
    /* get */ \
    V* hm_##K##_##V##_get(hm_##K##_##V* hm, K key) { \
        if (hm->buckets.len == 0) return NULL; \
        size_t idx = hm->hash_fn(key) % hm->buckets.len; \
        hm_bucket_##K##_##V* bucket = vhm_bucket_##K##_##V##_get(&hm->buckets, idx); \
        LOG_INFO("Iterating, len: %d", bucket->entries.len); \
        for (size_t i = 0; i < bucket->entries.len; ++i) { \
            hm_entry_##K##_##V* e = vhm_entry_##K##_##V##_get(&bucket->entries, i); \
            LOG_INFO("key: %s and key: %s", e->key, key); \
            if (hm->cmp_fn(e->key, key)) return &e->value; \
            LOG_INFO("Sorry, not found"); \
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

#define HASHMAP(K, V) \
    DECLARE_HASHMAP(K, V) \
    DEFINE_HASHMAP(K, V)

#endif /* HASHMAP_H */
