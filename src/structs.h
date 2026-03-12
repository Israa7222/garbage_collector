#pragma once

#include <stdlib.h>

typedef struct page page_t;
typedef struct meta meta_t;
typedef struct stack_pointers stack_pointers_t;

#define PAGE_SIZE 2048

/// @brief Internal heap that keeps track of pages
struct internal_heap
{
    page_t **page_array;
    size_t initial_size;
    int total_alloc;
    int total_avail;
};

/// @brief A page containing 2048 bytes of memory
struct page
{
    void *start;
    void *first_free;
    bool *alloc_map;
    bool active;
    size_t total_alloc;
    int num_of_objects;
};

/// @brief Meta data describing what object has been allocated
struct meta
{
    char *format_string;
    void *forwarding_adress;
};

struct stack_pointers
{
    void **pointer_array;
    int num_of_pointers;
};