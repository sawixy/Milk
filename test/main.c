#include "../include/goroutine/goroutine.h"
#include "../include/goroutine/scheduler.h"

#include <stdio.h>


void func(int a, int b){
    while (1){
        printf("THREAD WORKING!\n");
        yield();
    }
}

int main(){
    init_scheduler();
    GO(func, 1, 2);
    while(1){
        printf("MAIN WORKING\n");
        yield();
    }
}
