#include <stdio.h>
#include <stdint.h>
#include "../src/alloc.h"

#define ALIGNMENT 16

int main(){

    void *ptr = tumalloc(10);

    if(ptr == NULL){
        printf("TEST FAIL\n");
        return 1;
    }

    if(((uintptr_t)ptr % ALIGNMENT) != 0){
        printf("TEST FAIL: pointer not aligned\n");
        return 1;
    }

    printf("TEST PASS\n");
    return 0;
}