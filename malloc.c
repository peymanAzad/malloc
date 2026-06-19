#include "malloc.h"
#include <stdint.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

static Block head = {0, &head};
static Block *hptr = &head;
static Block *alloc_blocks(size_t);

void *sbrk(intptr_t _alpha);

void *_malloc(size_t num_bytes) {
    size_t num_blocks = (num_bytes + HEADER_SIZE - 1) / HEADER_SIZE + 1;
    Block *prev, *cursor;
    for (prev = hptr, cursor = prev->next_free; cursor != hptr;
         prev = cursor, cursor = cursor->next_free) {
        if (cursor->size >= num_blocks) {
            break;
        }
    }
    if (cursor == hptr) {
        if ((cursor = alloc_blocks(num_blocks)) == NULL)
            return NULL;
        prev = hptr;
        while (prev->next_free != cursor)
            prev = prev->next_free;
    }
    if (cursor->size - num_blocks <=
        HEADER_SIZE) { // allocate the entire free block
        prev->next_free = cursor->next_free;
        return cursor + 1;
    } else { // allocate from tail of the free block
        cursor->size -= num_blocks;
        Block *block = (cursor + cursor->size);
        block->size = num_blocks;
        block->next_free = cursor->next_free;
        return block + 1;
    }
}

static Block *alloc_blocks(size_t numblocks) {
    if (numblocks < MIN_ALLOC)
        numblocks = MIN_ALLOC;
    char *cp;
    if (numblocks * HEADER_SIZE > MAX_BRK)
        cp = mmap(NULL, numblocks * HEADER_SIZE, PROT_READ | PROT_WRITE,
                  MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);

    else
        cp = sbrk(numblocks * HEADER_SIZE);
    if (cp == (char *)-1) {
        return NULL;
    }
    Block *block = (Block *)cp;
    block->size = numblocks;
    _free(block + 1);
    return block;
}

void _free(void *p) {
    Block *block = (Block *)p - 1;
    Block *cursor;
    for (cursor = hptr; !(cursor < block && cursor->next_free > block);
         cursor = cursor->next_free) {
        if (cursor >= cursor->next_free &&
            (block > cursor || block < cursor->next_free)) {
            break;
        }
    }
    if (block + block->size == cursor->next_free) {
        block->size += cursor->next_free->size;
        block->next_free = cursor->next_free->next_free;
        cursor->next_free = block;
    } else {
        block->next_free = cursor->next_free;
    }
    if (cursor + cursor->size == block) {
        cursor->size += block->size;
        cursor->next_free = block->next_free;
    } else {
        cursor->next_free = block;
    }
}
