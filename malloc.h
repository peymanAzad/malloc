#ifndef MALLOC_H
#define MALLOC_H

#include <stddef.h>
#include <stdalign.h>
#include <stdbool.h>
#include <stdlib.h>

#define MIN_ALLOC 1024
#define MAX_BRK (1024 * 1024 * 4) //4MB maximum heap allocation size, larger sizes handled by mmap()
#define ALIGNMENT alignof(max_align_t)
#define ALIGN(size) (((size) + ALIGNMENT - 1) & ~(ALIGNMENT - 1))
#define HEADER_SIZE ALIGN(sizeof(Block))

typedef struct Block {
    size_t size;
    struct Block *next_free;
} Block;

void *_malloc(size_t size);
void _free(void *p);

#endif
