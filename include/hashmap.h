#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>
#include "vec.h"
#include "aliases.h"

#define MIN_HM_CAPACITY 16

static size_t hash_to_size(const unsigned char hash[SHA256_DIGEST_LENGTH]) {
    size_t result = 0;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i += sizeof(size_t)) {
        size_t chunk = 0;
        int bytes_to_copy = (SHA256_DIGEST_LENGTH - i) < sizeof(size_t) 
                          ? (SHA256_DIGEST_LENGTH - i) 
                          : sizeof(size_t);
        memcpy(&chunk, hash + i, bytes_to_copy);
        result ^= chunk;
    }
    return result;
}

#ifdef STR_HASH
size_t hm_str_hash(char *str) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((const unsigned char*)str, strlen(str), hash);
    return hash_to_size(hash);
}

int hm_str_cmp(const char* a, const char* b) {
    return strcmp(a, b) == 0;
}
#endif

#ifdef INT_HASH
size_t hm_int_hash(int value) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)&value, sizeof(int), hash);
    return hash_to_size(hash);
}

int hm_int_cmp(int a, int b) {
    return a == b;
}
#endif

#ifdef FLOAT_HASH
size_t hm_float_hash(float value) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)&value, sizeof(float), hash);
    return hash_to_size(hash);
}

int hm_float_cmp(float a, float b) {
    return a == b;
}
#endif

#ifdef CHAR_HASH
size_t hm_char_hash(char value) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)&value, sizeof(char), hash);
    return hash_to_size(hash);
}

int hm_char_cmp(char a, char b) {
    return a == b;
}
#endif

#ifdef LONG_LONG_HASH
size_t hm_long_long_hash(long long value) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)&value, sizeof(long long), hash);
    return hash_to_size(hash);
}

int hm_long_long_cmp(const long long a, const long long b) {
    return a == b;
}
#endif

#ifdef DOUBLE_HASH
size_t hm_double_hash(double value) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char*)&value, sizeof(double), hash);
    return hash_to_size(hash);
}

int hm_double_cmp(double a, double b) {
    return a == b;
}
#endif

#define DEFINE_HASHMAP(K, V) \
    typedef size_t (*hash_func)(K); \
    typedef int (*cmp_func)(K, K); \
     \
    typedef struct hm_entry_##K##_##V { \
        K key; \
        V value; \
    } hm_entry_##K##_##V; \
    \
    DEFINE_VEC(hm_entry_##K##_##V) \
    \
    typedef struct hm_bucket_##K##_##V { \
        vhm_entry_##K##_##V entries; \
    } hm_bucket_##K##_##V; \
    \
    DEFINE_VEC(hm_bucket_##K##_##V) \
    \
    typedef struct hm_##K##_##V { \
        vhm_bucket_##K##_##V buckets; \
        hash_func hash_fn; \
        cmp_func cmp_fn; \
        size_t size; \
    } hm_##K##_##V; \
    \
    hm_##K##_##V hm_##K##_##V##_new(hash_func hash_fn, cmp_func cmp_fn) { \
        hm_##K##_##V hm; \
        hm.hash_fn = hash_fn; \
        hm.cmp_fn = cmp_fn; \
        hm.size = 0; \
        hm.buckets = vhm_bucket_##K##_##V##_new(MIN_HM_CAPACITY); \
        for (size_t i = 0; i < MIN_HM_CAPACITY; i++) { \
            hm_bucket_##K##_##V bucket; \
            bucket.entries = vhm_entry_##K##_##V##_new(0); \
            vhm_bucket_##K##_##V##_push_back(&hm.buckets, bucket); \
        } \
        return hm; \
    } \
    \
    void hm_##K##_##V##_resize(hm_##K##_##V* hm, size_t new_capacity) { \
        vhm_bucket_##K##_##V new_buckets = vhm_bucket_##K##_##V##_new(new_capacity); \
        for (size_t i = 0; i < new_capacity; i++) { \
            hm_bucket_##K##_##V bucket; \
            bucket.entries = vhm_entry_##K##_##V##_new(0); \
            vhm_bucket_##K##_##V##_push_back(&new_buckets, bucket); \
        } \
        \
        for (size_t i = 0; i < hm->buckets.len; i++) { \
            hm_bucket_##K##_##V* bucket = &hm->buckets.data[i]; \
            for (size_t j = 0; j < bucket->entries.len; j++) { \
                hm_entry_##K##_##V* entry = &bucket->entries.data[j]; \
                size_t new_index = hm->hash_fn(entry->key) % new_capacity; \
                vhm_entry_##K##_##V##_push_back(&new_buckets.data[new_index].entries, *entry); \
            } \
        } \
        \
        for (size_t i = 0; i < hm->buckets.len; i++) { \
            vhm_entry_##K##_##V##_free(&hm->buckets.data[i].entries); \
        } \
        vhm_bucket_##K##_##V##_free(&hm->buckets); \
        hm->buckets = new_buckets; \
    } \
    \
    void hm_##K##_##V##_set(hm_##K##_##V* hm, K key, V value) { \
        printf("set 1\n"); \
        if (hm->size >= hm->buckets.len * 0.75) { \
            hm_##K##_##V##_resize(hm, hm->buckets.len * 2); \
        } \
        \
        printf("set 2\n"); \
        size_t index = hm->hash_fn(key) % hm->buckets.len; \
        hm_bucket_##K##_##V* bucket = &hm->buckets.data[index]; \
        \
        printf("set 3\n"); \
        for (size_t i = 0; i < bucket->entries.len; i++) { \
            printf("index: %d, len: %d, capcity: %d, key: %d\n", index, hm->buckets.len, hm->buckets.capacity, key); \
            if (hm->cmp_fn(bucket->entries.data[i].key, key)) { \
                bucket->entries.data[i].value = value; \
                return; \
            } \
        } \
        \
        printf("set 4\n"); \
        hm_entry_##K##_##V entry = {key, value}; \
        vhm_entry_##K##_##V##_push_back(&bucket->entries, entry); \
        hm->size++; \
    } \
    \
    V* hm_##K##_##V##_get(hm_##K##_##V* hm, K key) { \
        size_t index = hm->hash_fn(key) % hm->buckets.len; \
        hm_bucket_##K##_##V* bucket = &hm->buckets.data[index]; \
        \
        for (size_t i = 0; i < bucket->entries.len; i++) { \
            if (hm->cmp_fn(bucket->entries.data[i].key, key)) { \
                return &bucket->entries.data[i].value; \
            } \
        } \
        \
        return NULL; \
    } \
    \
    int hm_##K##_##V##_remove(hm_##K##_##V* hm, K key) { \
        size_t index = hm->hash_fn(key) % hm->buckets.len; \
        hm_bucket_##K##_##V* bucket = &hm->buckets.data[index]; \
        \
        for (size_t i = 0; i < bucket->entries.len; i++) { \
            if (hm->cmp_fn(bucket->entries.data[i].key, key)) { \
                vhm_entry_##K##_##V##_pop(&bucket->entries, i); \
                hm->size--; \
                return 1; \
            } \
        } \
        \
        return 0; \
    } \
    \
    void hm_##K##_##V##_free(hm_##K##_##V* hm) { \
        for (size_t i = 0; i < hm->buckets.len; i++) { \
            vhm_entry_##K##_##V##_free(&hm->buckets.data[i].entries); \
        } \
        vhm_bucket_##K##_##V##_free(&hm->buckets); \
        hm->size = 0; \
    }

#endif // HASHMAP_H
