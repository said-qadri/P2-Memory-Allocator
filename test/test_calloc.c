#include <stdio.h>
#include "../src/alloc.h"

int main() {

    int *arr = (int *)tucalloc(10, sizeof(int));

    if(arr == NULL){
        printf("TEST FAIL: calloc returned NULL\n");
        return 1;
    }

    for(int i = 0; i < 10; i++){
        if(arr[i] != 0){
            printf("TEST FAIL: calloc not zero initialized\n");
            return 1;
        }
    }

    printf("TEST PASS -Calloc()\n");
    return 0;
}