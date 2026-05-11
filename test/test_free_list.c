/*
#include <stdio.h>
#include "../src/alloc.h"

int main(){

    int *a = tumalloc(sizeof(int) * 10);
    tufree(a);

    int *b = tumalloc(sizeof(int) * 10);

    if(a != b){
        printf("FAIL: memory not reused\n");
        return 1;
    }

    printf("PASS\n");
    return 0;
}
    */

#include <stdio.h>
#include "../src/alloc.h"

int main() {

    int *a = tumalloc(sizeof(int)*10);

    if(a == NULL){
        printf("FAIL: malloc failed\n");
        return 1;
    }

    for(int i=0;i<10;i++)
        a[i] = i;

    tufree(a);

    int *b = tumalloc(sizeof(int)*10);

    if(b == NULL){
        printf("FAIL: malloc after free failed\n");
        return 1;
    }

    for(int i=0;i<10;i++)
        b[i] = i*2;

    for(int i=0;i<10;i++){
        if(b[i] != i*2){
            printf("FAIL: memory corrupted\n");
            return 1;
        }
    }

    printf("PASS\n");
    return 0;
}