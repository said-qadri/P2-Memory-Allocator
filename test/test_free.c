#include <stdio.h>
#include "../src/alloc.h"

int main(){

    int *arr = tumalloc(sizeof(int) * 5);

    if(arr == NULL){
        printf(" TEST FAIL\n");
        return 1;
    }

    tufree(arr);

    printf("TEST PASS -Free()\n");
    return 0;
}