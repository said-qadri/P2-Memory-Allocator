#include <stdio.h>
#include "../src/alloc.h"

int main() {

    int *arr = tumalloc(sizeof(int) * 5);

    for(int i = 0; i < 5; i++){
        arr[i] = i;
    }

    arr = turealloc(arr, sizeof(int) * 10);

    if(arr == NULL){
        printf("TEST FAIL: realloc returned NULL\n");
        return 1;
    }

    for(int i = 0; i < 5; i++){
        if(arr[i] != i){
            printf("TEST FAIL: realloc lost original data\n");
            return 1;
        }
    }

    printf("TEST PASS -Realloc()\n");
    return 0;
}