#include <coroutine/coroutine.h>
#include <vec.h>
#include <pthread.h>

DEFINE_VEC(Coroutine)

vCoroutine coros;

void init_scheduler(){
    coros = vCoroutine_new(0);
}

void start_coroutine(func fn, int n, ...){
    if (coros.len == 0){
        
    }
}
