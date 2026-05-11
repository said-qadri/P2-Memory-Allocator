#include <stdio.h>
#include "../src/alloc.h"

int main() {

    int *arr = (int *)tumalloc(sizeof(int) * 5);

    if(arr == NULL){
        printf("TEST FAIL: malloc returned NULL\n");
        return 1;
    }

    for(int i = 0; i < 5; i++){
        arr[i] = i * 10;
    }

    for(int i = 0; i < 5; i++){
        if(arr[i] != i * 10){
            printf("TEST FAIL: incorrect memory write\n");
            return 1;
        }
    }

    printf("TEST PASS -Malloc()\n");
    return 0;
}