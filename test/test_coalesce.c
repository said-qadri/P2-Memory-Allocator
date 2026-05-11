#include <stdio.h>
#include "../src/alloc.h"

int main(){

    int *a = tumalloc(100);
    int *b = tumalloc(100);

    tufree(a);
    tufree(b);

    int *c = tumalloc(180);

    if(c == NULL){
        printf("TEST FAIL: coalesce did not merge blocks\n");
        return 1;
    }

    printf("TEST PASS\n");
    return 0;
}