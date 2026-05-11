#include <stdio.h>
#include "../src/alloc.h"

int main() {

    void *a = tumalloc(100);
    void *b = tumalloc(100);
    void *c = tumalloc(100);

    tufree(a);
    tufree(b);
    tufree(c);

    void *x = tumalloc(50);
    void *y = tumalloc(50);

    if(x == y) {
        printf("TEST FAIL: next fit not advancing\n");
        return 1;
    }

    printf("PASS the next fit\n");
    return 0;
}