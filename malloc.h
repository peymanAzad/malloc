#ifndef MALLOC_H
#define MALLOC_H

#include <stdbool.h>
#include <stdlib.h>

#define MIN_ALLOC 1024

typedef struct Block {
    size_t size;
    bool is_free;
    struct Block *next_free;
} Block;

void *_malloc(size_t size);
void _free(void *p);

#endif
