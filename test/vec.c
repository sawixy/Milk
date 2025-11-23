#include <milk/aliases.h>
#include <milk/collections/macro_vec.h>
#include <stdio.h>
#include <milk/log.h>
#include <stdint.h>

const u64 k = 4543;

DECLARE_VEC(str);
DEFINE_VEC(str);

int main(){
    vstr v = vstr_new(1);
    vstr_set(&v, 0, "Hello World!");
    vstr_push_back(&v, "WTF? It working?");

    str* s = vstr_get(&v, 0);
    if (!s){
        LOG_ERROR("Фаак, не работает, опять NULL");
    }

    LOG_INFO("Йоооу, работает: %s", *s);

    s = vstr_get(&v, 1);
    if (!s){
        LOG_ERROR("Фаак, не работает, опять NULL");
    }
    LOG_INFO("Йоооу, работает ещё раз: %s", *s);
}
