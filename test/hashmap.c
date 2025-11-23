#include <stdio.h>
#include <milk/log.h>
#include <assert.h>

#include <milk/collections/hashmap.h>

HASHMAP(str, int)

int main() {
    printf("=== BASIC HASHMAP TEST ===\n");
    
    hm_str_int map = hm_str_int_new(hm_str_hash, hm_str_cmp);
    printf("✓ HashMap created\n");
    
    hm_str_int_set(&map, "apple", 10);
    hm_str_int_set(&map, "banana", 20);
    hm_str_int_set(&map, "cherry", 30);
    printf("✓ Elements added\n");
    
    int* val1 = hm_str_int_get(&map, "apple");
    int* val2 = hm_str_int_get(&map, "banana");
    int* val3 = hm_str_int_get(&map, "cherry");
    
    assert(val1 != NULL);
    assert(val2 != NULL);
    assert(val3 != NULL);
    printf("✓ Elements retrieved correctly\n");
    
    hm_str_int_set(&map, "apple", 100);
    val1 = hm_str_int_get(&map, "apple");
    assert(val1 != NULL && *val1 == 100);
    printf("✓ Element updated\n");
    
    int* val4 = hm_str_int_get(&map, "nonexistent");
    assert(val4 == NULL);
    printf("✓ Non-existent element returns NULL\n");
    
    i32 removed = hm_str_int_remove(&map, "banana");
    assert(removed == 1);
    val2 = hm_str_int_get(&map, "banana");
    assert(val2 == NULL);
    printf("✓ Element removed\n");
    
    removed = hm_str_int_remove(&map, "nonexistent");
    assert(removed == 0);
    printf("✓ Removing non-existent returns 0\n");
    
    val1 = hm_str_int_get(&map, "apple");
    val3 = hm_str_int_get(&map, "cherry");
    assert(val1 != NULL && *val1 == 100);
    assert(val3 != NULL && *val3 == 30);
    printf("✓ Other elements remain after removal\n");
    
    hm_str_int_free(&map);
    printf("✓ HashMap freed\n");
    
    printf("🎉 ALL BASIC TESTS PASSED!\n\n");
}
