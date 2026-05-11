/* Modified memory allocator project version for Said Qadri */

#include "alloc.h"

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define ALIGNMENT 16

static free_block *HEAD = NULL;

/* ================= ALIGN ================= */
size_t align(size_t size) {
    return (size + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1);
}

/* ================= SPLIT ================= */
void *split(free_block *block, int size) {
    if (block->size < size + sizeof(free_block)) {
        return NULL;
    }

    free_block *new_block =
        (free_block *)((char *)block + sizeof(free_block) + size);

    new_block->size = block->size - size - sizeof(free_block);
    new_block->next = block->next;

    block->size = size;
    block->next = new_block;

    return block;
}

/* ================= REMOVE ================= */
void remove_free_block(free_block *block) {
    if (!HEAD) return;

    if (HEAD == block) {
        HEAD = HEAD->next;
        return;
    }

    free_block *curr = HEAD;
    while (curr->next) {
        if (curr->next == block) {
            curr->next = block->next;
            return;
        }
        curr = curr->next;
    }
}

/* ================= FIND BLOCK ================= */
free_block *find_free(size_t size) {
    free_block *curr = HEAD;

    while (curr) {
        if (curr->size >= size) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

/* ================= COALESCE ================= */
void merge_adjacent_blocks_all() {
    free_block *curr = HEAD;

    while (curr && curr->next) {
        char *end = (char *)curr + sizeof(free_block) + curr->size;

        if (end == (char *)curr->next) {
            curr->size += sizeof(free_block) + curr->next->size;
            curr->next = curr->next->next;
        } else {
            curr = curr->next;
        }
    }
}

/* ================= DO_ALLOC ================= */
void *do_alloc(size_t size) {
    void *ptr = sbrk(size + sizeof(header));
    if (ptr == (void *)-1) {
        return NULL;
    }

    header *h = (header *)ptr;
    h->size = size;
    h->magic = 1234;

    return (void *)(h + 1);
}

/* ================= MALLOC ================= */
void *tumalloc(size_t size) {
    if (size == 0) return NULL;

    size = align(size);

    free_block *block = find_free(size);

    if (block) {
        split(block, size);
        remove_free_block(block);

        header *h = (header *)block;
        h->size = size;
        h->magic = 1234;

        return (void *)(h + 1);
    }

    return do_alloc(size);
}

/* ================= CALLOC ================= */
void *tucalloc(size_t num, size_t size) {
    size_t total = num * size;

    void *ptr = tumalloc(total);
    if (ptr) {
        memset(ptr, 0, total);
    }

    return ptr;
}

/* ================= REALLOC ================= */
void *turealloc(void *ptr, size_t new_size) {
    if (!ptr) return tumalloc(new_size);

    header *h = (header *)ptr - 1;

    if (h->size >= new_size) {
        return ptr;
    }

    void *new_ptr = tumalloc(new_size);
    if (!new_ptr) return NULL;

    memcpy(new_ptr, ptr, h->size);
    tufree(ptr);

    return new_ptr;
}

/* ================= FREE ================= */
void tufree(void *ptr) {
    if (!ptr) return;

    header *h = (header *)ptr - 1;

    free_block *block = (free_block *)h;
    block->size = h->size;

    block->next = HEAD;
    HEAD = block;

    merge_adjacent_blocks_all();
}