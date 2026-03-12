#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct page page_t;
typedef struct internal_heap internal_heap_t;
typedef struct stack_pointers stack_pointers_t;

/// @brief creates a heap
/// @param bytes Size of desired heap
/// @return a heap
internal_heap_t *heap_create(size_t bytes);

/// @brief destroys a heap
/// @param heap Heap to destroy
void heap_destroy(internal_heap_t *heap);

/// @brief Allocates raw data
/// @param heap Heap to allocate on
/// @param bytes Size of desired allocation
/// @return a pointer to allocated object on heap
void *alloc_raw_data(internal_heap_t *heap, size_t bytes);

/// @brief Allocates data according to the layout
/// @param heap Heap to allocate on
/// @param layout The format string of the desired struct to allocate
/// @return a pointer to allocated object on heap
void *alloc_struct(internal_heap_t *heap, char *layout);

/// @brief Allocates object on heap
///
/// Valid characters in format strings are:
/// - 'i' -- for sizeof(int) bytes 'raw' data
/// - 'l' -- for sizeof(long) bytes 'raw' data
/// - 'f' -- for sizeof(float) bytes 'raw' data
/// - 'c' -- for sizeof(char) bytes 'raw' data
/// - 'd' -- for sizeof(double) bytes 'raw' data
/// - '*' -- for a sizeof(void *) bytes pointer value
/// - '\0' -- null-character terminates the format string
///
/// @param heap Heap to allocate on
/// @param bytes 0 if user wants to allocate struct, else it is amount of bytes to allocate
/// @param layout the format string
/// @return a pointer to the allocated object on the heap. Else if input is invalid then NULL
void *alloc(internal_heap_t *heap, size_t bytes, char *layout);

/// @brief Deactivates pages without living objects
/// @param heap Heap where objects are stored
/// @param pointer_array Array of pointers into the heap
void page_deactivate(internal_heap_t *heap, stack_pointers_t *sp);

/// @brief Calculates size of struct according to its format_string
/// @param format_string String representing struct
/// @return The sum of every individual type in format_string
size_t parse_format_string(char *format_string);

/// @brief Duplicates a string and allocates it on heap
/// @param heap Heap where objects are stored
/// @param str String to duplicate
/// @return a pointer to the string allocated on heap
char *string_duplicate(internal_heap_t *heap, char *str);

/// @brief Calculates memory used by user's objects
/// @param heap Heap where objects are stored
/// @return the amount of used memory in heap
size_t used_memory(internal_heap_t *heap);

/// @brief Calulates available memory
/// @param heap Heap where objects are stored
/// @return the amount of available memory in heap
size_t avail_memory(internal_heap_t *heap);
