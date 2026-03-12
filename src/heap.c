#include "heap.h"
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include "structs.h"

#define PAGE_SIZE 2048

//TODO indexering för void * steppar för långt, vi borde dela med sizeof(void *)

// Functions in need of declaring
void page_activate(internal_heap_t *heap, void *pointer);

page_t *page_create(size_t bytes)
{
    page_t *new_page = calloc(1, sizeof(page_t));
    new_page->start = calloc(1, bytes);
    new_page->first_free = new_page->start;
    new_page->alloc_map = calloc(bytes/16, sizeof(bool));
    new_page->total_alloc = 0;
    new_page->active = false;
    new_page->num_of_objects = 0;
    return new_page;
}

internal_heap_t *heap_create(size_t bytes)
{
    // Make sure bytes is divisble by PAGE_SIZE
    // otherwise give user more memory than they wanted
    while (bytes % PAGE_SIZE != 0)
    {
        bytes++;
    }

    int page_amount = (bytes / PAGE_SIZE);

    internal_heap_t *new_heap = calloc(1, sizeof(internal_heap_t));
    new_heap->page_array = calloc(page_amount, sizeof(page_t *));

    for (int i = 0; i < page_amount; i++)
    {
        new_heap->page_array[i] = page_create(PAGE_SIZE);
    }

    new_heap->total_alloc = 0;
    new_heap->total_avail = bytes;
    new_heap->initial_size = bytes;

    return new_heap;
}

void free_page_array(page_t **page_array, size_t size)
{
    int page_amount = (size / PAGE_SIZE);
    for (int i = 0; i < page_amount; i++)
    {
        free(page_array[i]->start);
        free(page_array[i]->alloc_map);
        free(page_array[i]);
    }
}

void heap_destroy(internal_heap_t *heap)
{
    free_page_array(heap->page_array, heap->initial_size);
    free(heap->page_array);
    free(heap);
}

bool page_has_space(page_t *page, size_t bytes)
{
    if ((int)(bytes + sizeof(meta_t)) <= (int)(PAGE_SIZE - (page->first_free - page->start)))
    {
        return true;
    }
    return false;
}

page_t *find_first_free_page(internal_heap_t *heap, size_t bytes)
{
    page_t *current_page = NULL;
    page_t *potential_page = NULL;
    bool potential_found = false;
    for (int i = 0; i < (int)(heap->initial_size / PAGE_SIZE); i++)
    {
        if (page_has_space(heap->page_array[i], bytes))
        {
            // Save the first free page in case we dont find any active page
            if (potential_found == false)
            {
                // First inactive page with enough space
                potential_page = heap->page_array[i];
                potential_found = true;
            }
            if (heap->page_array[i]->active == true)
            {
                // First active page with enough space
                current_page = heap->page_array[i];
                break;
            }
        }
    }

    // if we didnt find any active page, take the first free page
    if (current_page == NULL)
        current_page = potential_page;

    return current_page;
}

void *pointer_to_return(internal_heap_t *heap, page_t *current_page, char *layout, size_t bytes)
{
    // Store meta data
    meta_t *meta_data = (meta_t *)current_page->first_free;
    meta_data->format_string = layout;
    meta_data->forwarding_adress = NULL;

    // Store user alloc
    void *to_return = current_page->first_free + sizeof(meta_t);

    //Makes adresses 16 byte-alligned
    size_t internal_bytes = bytes;
    while (internal_bytes % 16 != 0)
    {
        internal_bytes++;
    }

    // Updating page values
    current_page->first_free += sizeof(meta_t) + internal_bytes;
    current_page->alloc_map[(to_return - current_page->start)/16] = true;
    current_page->active = true;
    current_page->total_alloc += bytes;
    current_page->num_of_objects += 1;

    // Update heap size values
    heap->total_alloc += bytes;
    heap->total_avail -= sizeof(meta_t) + internal_bytes;

    return to_return;
}

void *alloc(internal_heap_t *heap, size_t bytes, char *layout)
{
    // bytes is less than 0 or, object is to large for allocating or, bytes and layout is used simultaneously
    if ((int)bytes < 0 || bytes > (PAGE_SIZE - sizeof(meta_t)) || (bytes > 0 && layout != NULL))
    {
        return NULL;
    }

    // bytes == 0 if we want to alloc a struct
    if (bytes == 0)
    {
        // bytes == 0 and layout == NULL, something is wrong
        if (layout == NULL)
        {
            return NULL;
        }
        bytes = parse_format_string(layout);

        // If layout contains invalid char then NULL
        if (bytes == 0)
        {
            return NULL;
        }
    }

    // Find which page to allocate in
    page_t *current_page = find_first_free_page(heap, bytes);

    return pointer_to_return(heap, current_page, layout, bytes);
}

// Maps char to its type size
size_t parse_format_char(char format_char)
{
    char c = format_char;
    if (c == '*')
        return sizeof(void *);
    else if (c == 'i')
        return sizeof(int);
    else if (c == 'c')
        return sizeof(char);
    else if (c == 'l')
        return sizeof(long);
    else if (c == 'f')
        return sizeof(float);
    else if (c == 'd')
        return sizeof(double);
    else
        return 0;
}

// Returns null if format string is not supported
size_t parse_format_string(char *format_string)
{
    int length = strlen(format_string);
    size_t size = 0;
    for (int i = 0; i < length; i++)
    {
        size_t value = parse_format_char(format_string[i]);
        if (value == 0)
        {
            printf("Not a supported format string\n");
            return 0;
        }
        size += value;
    }

    return size;
}

page_t *page_find(internal_heap_t *heap, void *pointer)
{
    for (int i = 0; i < (int)(heap->initial_size / PAGE_SIZE); i++)
    {
        page_t *current_page = heap->page_array[i];
        if (pointer > current_page->start && pointer < (current_page->start + PAGE_SIZE))
        {
            return current_page;
        }
    }
    return NULL;
}

void iterate_format_string_pointers(internal_heap_t *heap, void *pointer, char *format_string)
{
    size_t offset = 0;

    int length = strlen(format_string);
    for (int i = 0; i < length; i++)
    {
        char current_char = format_string[i];
        void *current_pointer = pointer + offset;

        if (current_char == '*')
        {
            void **new_pointer = (void **)current_pointer;
            page_activate(heap, new_pointer[0]);
        }
        // TODO: can parse_format_char return null here?
        offset += parse_format_char(current_char);
    }
}

void page_activate(internal_heap_t *heap, void *pointer)
{
    // TODO: add check if meta actually exists, can be a faulty pointer

    meta_t *current_meta = pointer - sizeof(meta_t);

    if (current_meta->format_string == NULL)
    {
        page_t *toActivate = page_find(heap, pointer);
        toActivate->active = true;
    }
    else
    {
        iterate_format_string_pointers(heap, pointer, current_meta->format_string);
    }
}

void page_deactivate(internal_heap_t *heap, stack_pointers_t *sp)
{
    // Deactivates all pages
    for (int i = 0; i < (int)(heap->initial_size / PAGE_SIZE); i++)
    {
        page_t *current_page = heap->page_array[i];
        current_page->active = false;
    }

    int array_size = sp->num_of_pointers;

    // Active all pages with pointers pointing to them
    for (int i = 0; i < array_size; i++)
    {
        void *current_pointer = sp->pointer_array[i];
        page_activate(heap, current_pointer);
    }

    // Reset pointer of all deactivated pages back to start and
    // updated total available memory
    for (int i = 0; i < (int)(heap->initial_size / PAGE_SIZE); i++)
    {
        page_t *current_page = heap->page_array[i];
        if (current_page->start < current_page->first_free && current_page->active == false)
        {
            heap->total_avail += current_page->first_free - current_page->start;
            heap->total_alloc -= current_page->total_alloc;
            current_page->first_free = current_page->start;
            current_page->num_of_objects = 0;
        }
    }
}

char *string_duplicate(internal_heap_t *heap, char *str)
{
    int length = strlen(str);
    char *pointer = alloc(heap, length * sizeof(char) + 1, NULL);
    for (int i = 0; i < length; i++)
    {
        pointer[i] = str[i];
    }
    pointer[length] = '\0';
    return pointer;
}

size_t used_memory(internal_heap_t *heap)
{
    return heap->total_alloc;
}

size_t avail_memory(internal_heap_t *heap)
{
    return heap->total_avail;
}
