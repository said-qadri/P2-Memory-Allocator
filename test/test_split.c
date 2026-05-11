#include <stdio.h>
#include "../src/alloc.h"

int main(){

    int *a = tumalloc(sizeof(int)*100);

    tufree(a);

    int *b = tumalloc(sizeof(int)*10);

    if(b == NULL){
        printf("TEST FAIL\n");
        return 1;
    }

    printf("TESt PASS\n");
    return 0;
}