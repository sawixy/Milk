#include <milk/aliases.h>
#include <milk/collections/vector.h>
#include <stdio.h>

const int k = 100000;

int main(){
    vec v = new_vec(k);

    for (int i = 0; i < k; i++){
        vec_set(&v, i, (void*)i);
    }

    for (int i = 0; i < k; i++){
        i32* j;
        if ((j = (i32*)vec_get(&v, i)) == NULL) {
            printf("Нууу, чел... не получилось не фортануло get вернул %d\n", j);
            printf("Ты пытался получить по индексу %d, а длина вектора %d, сечёшь?\n", i, v.len);
            printf("Либо ты взял неверный указатель на vec, либо ты взял это меньше нуля\n");
            break;
        }
        else {
            printf("Йоу, да ты крутой, починил такой сложный баг\nКстати ты достал: %d\n", *j);
        }
    }
    
    free_vec(&v);
    printf("Vector freed successfully\n");
    return 0;
}
