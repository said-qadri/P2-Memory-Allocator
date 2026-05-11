#include <stdio.h>
#include "../src/alloc.h"

int main() {

    void *a = tumalloc(100);
    void *b = tumalloc(200);
    void *c = tumalloc(300);

    tufree(a);
    tufree(b);
    tufree(c);

    void *x = tumalloc(150);

    if(x != c) {
        printf("TEST FAIL: not worst fit\n");
        return 1;
    }

    printf("PASS the worst fit\n");
    return 0;
}