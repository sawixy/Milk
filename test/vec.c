#include <milk/aliases.h>
#include <milk/vec.h>
#include <stdio.h>

DEFINE_VEC(i32)

const int k = 100000;

int main(){
    vi32 vec = vi32_new(k);
    printf("Created vector: len=%d, capacity=%d chunks, max_chunks=%d\n", 
           vec.len, vec.capacity, MAX_CHUNKS);

    for (int i = 0; i < k; i++){
        vi32_set(&vec, i, i);
    }

    for (int i = 0; i < k; i++){
        i32* v;
        if ((v = vi32_get(&vec, i)) == NULL) {
            printf("Нууу, чел... не получилось не фортануло get вернул %d\n", v);
            printf("Ты пытался получить по индексу %d, а длина вектора %d, сечёшь?\n", i, vec.len);
            printf("Либо ты взял неверный указатель на vec, либо ты взял это меньше нуля\n");
            break;
        }
        else {
            printf("Йоу, да ты крутой, починил такой сложный баг\nКстати ты достал: %d\n", *v);
        }
    }
    
    vi32_free(&vec);
    printf("Vector freed successfully\n");
    return 0;
}
