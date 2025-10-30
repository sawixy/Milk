#define STR_HASH
#define INT_HASH
#include <milk/hashmap.h>
#include <stdio.h>

DEFINE_HASHMAP(str, i32)

int main() {
    hm_str_i32 hm = hm_str_i32_new(hm_str_hash, hm_str_cmp);
    
    hm_str_i32_set(&hm, "ABC", 12);
    printf("%s\n", hm_str_i32_get(&hm, "ABC"));
}
