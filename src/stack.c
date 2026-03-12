#include <stdlib.h>
#include "heap.h"
#include "structs.h"
#include <setjmp.h>

#define Dump_registers()                        \
  jmp_buf env;                                  \
  if (setjmp(env)) abort();                     \

/*
static bool page_find(page_t **page_array, void *pointer)
{
    for (int i = 0; i < (int) (sizeof(page_array) / 8); i++)
    {
        page_t *current_page = page_array[i];
        if (pointer > current_page->start && pointer < (current_page->start + PAGE_SIZE))
        {
            return true;
        }
    }
    return false;
}
*/

static bool page_iterator(internal_heap_t *heap, void *pointer)
{
    for (int i = 0; i < (int) (heap->initial_size / PAGE_SIZE); i++)
    {
        page_t *current_page = heap->page_array[i];
        if ((int) pointer > (int) current_page->start && (int) pointer < (int) (current_page->start + PAGE_SIZE))
        {
            return true;
        }
    }
    return false;
}

stack_pointers_t *find_stack_pointers(internal_heap_t *heap) 
{	
	Dump_registers();

	stack_pointers_t *stack_pointers = calloc(1, sizeof(stack_pointers_t));
	stack_pointers->num_of_pointers	= 0;

	extern char **environ; // start of stack
	int tmp = 0;
	void *top = &tmp; //__builtin_frame_adress(0); // adress to top stack frame
	
	// try all sizeof(void *) block between top and environ. 
	// for each block, check that the adress is within any page in page_array. 
	int count = 0;
	for (int i = (int) top; i <= (int) environ; i += 1) {
		void *pointer = (void *) i;
		//printf("%lld", i/4);
		//puts("in for loop");
		count++;
		if (page_iterator(heap, pointer)) {
			puts("Page found!");
			stack_pointers->pointer_array[stack_pointers->num_of_pointers] = pointer;
			stack_pointers->num_of_pointers++;

		}

	}
	printf("%d", count);
	return stack_pointers;
}

