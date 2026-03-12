#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "gc.h"
#include "heap.h"

struct heap
{
    internal_heap_t *heap;
    bool unsafe_stack;
    float gc_threshold;
};

heap_t *h_init(size_t bytes, bool unsafe_stack, float gc_threshold)
{
    heap_t *new_heap = calloc(1, sizeof(heap_t));
    new_heap->heap = heap_create(bytes);
    new_heap->gc_threshold = gc_threshold;
    new_heap->unsafe_stack = unsafe_stack;
    return new_heap;
}

void h_delete(heap_t *h)
{
    heap_destroy(h->heap);
    free(h);
}

void h_delete_dbg(heap_t *h, void *dbg_value) {}

void *h_alloc_struct(heap_t *h, char *layout)
{
    return alloc(h->heap, 0, layout);
}

void *h_alloc_data(heap_t *h, size_t bytes)
{
    return alloc(h->heap, bytes, NULL);
}

size_t h_gc(heap_t *h)
{
    return 0;
}

size_t h_gc_dbg(heap_t *h, bool unsafe_stack)
{
    return 0;
}

char *h_str_dup(heap_t *h, char *str)
{
    return string_duplicate(h->heap, str);
}

size_t h_avail(heap_t *h)
{
    return avail_memory(h->heap);
}

size_t h_used(heap_t *h)
{
    return used_memory(h->heap);
}