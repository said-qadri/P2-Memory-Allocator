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

    if(x != b) {
        printf("TEST FAIL: not best fit\n");
        return 1;
    }

    printf("PASS the best fit\n");
    return 0;
}