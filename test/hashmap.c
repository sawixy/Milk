#define STR_HASH
#define INT_HASH
#include <milk/hashmap.h>
#include <stdio.h>

DEFINE_HASHMAP(str, i32)
DEFINE_HASHMAP(i32, str)

int main() {
    hm_str_i32 languages = hm_str_i32_new(hm_str_hash, hm_str_cmp);
    hm_i32_str test = hm_i32_str_new(hm_int_hash, hm_str_cmp);

    hm_str_i32_set(&languages, "C", 1);
    hm_str_i32_set(&languages, "Assembly", 2);
    hm_str_i32_set(&languages, "ZIG", 3);
    hm_str_i32_set(&languages, "Rust", 4);
    hm_str_i32_set(&languages, "Golang", 5);
    hm_str_i32_set(&languages, "C++", 6);
    hm_str_i32_set(&languages, "Python", 7);
    hm_str_i32_set(&languages, "JavaScript", 8);
    hm_str_i32_set(&languages, "C#", 9);
    hm_str_i32_set(&languages, "Java", 10);

    for (int i = 0; i < 1045; i++){
        hm_i32_str_set(&test, 10, "It`s work!!!!!");
    }
    
    char input[64];
    
    printf("My Tech Stack Ranking\n\n");

    while (1) {
        printf("Enter language: ");
        scanf("%63s", input);

        int* rank = hm_str_i32_get(&languages, input);
        if (rank == NULL) {
            printf("Sorry, I don't work with %s\n\n", input);
            continue;
        }
        
        printf("%s: Rank #%d\n\n", input, *rank);
    }
}
