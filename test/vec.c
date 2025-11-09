#include <milk/aliases.h>
#include <milk/collections/vector.h>
#include <stdio.h>
#include <milk/log.h>
#include <stdint.h>

const u64 k = 4543873948;

int main(){
    vec v = new_vec(k);

    for (int i = 0; i < k; i++){
        if (vec_set(&v, i, (void*)i)){
            continue;
        }
    }

    for (int i = 0; i < k; i++){
        i32* j;
        if ((j = (i32*)vec_get(&v, i)) == NULL) {
            break;
        }
        else {
            LOG_OK("%d", *j);
        }
    }
    
    free_vec(&v);
    printf("Vector freed successfully\n");
    return 0;
}
