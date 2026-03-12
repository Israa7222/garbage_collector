#include <CUnit/Basic.h>
#include <string.h>
#include <stdbool.h>
#include "heap.h"
#include "structs.h"

#define PAGE_SIZE 2048
#define META_DATA_SIZE 16

typedef struct test test_t;
typedef struct next_struct next_struct_t;

struct test
{
	char *string;
	next_struct_t *next;
	int i;
};

struct next_struct
{
	char *string;
	int i;
};

int init_suite(void)
{
	// Change this function if you want to do something *before* you
	// run a test suite
	return 0;
}

int clean_suite(void)
{
	// Change this function if you want to do something *after* you
	// run a test suite
	return 0;
}

void test_create_destroy()
{
	internal_heap_t *heap = heap_create(60000);
	CU_ASSERT_PTR_NOT_NULL(heap);
	heap_destroy(heap);
}

void test_alloc_raw()
{
	internal_heap_t *heap = heap_create(4096);
	void *pointer = alloc(heap, 4, NULL);
	CU_ASSERT_PTR_NOT_NULL(pointer);

	int *num = alloc(heap, sizeof(int), NULL);
	*num = 42;
	CU_ASSERT_EQUAL(*num, 42);

	heap_destroy(heap);
}

void test_alloc_struct()
{
	internal_heap_t *heap = heap_create(4096);

	test_t *test_struct = alloc(heap, 0, "**i");
	next_struct_t *next_struct = alloc(heap, 0, "*i");

	CU_ASSERT_PTR_NOT_NULL(test_struct);
	CU_ASSERT_PTR_NOT_NULL(next_struct);
	char *hej = string_duplicate(heap, "hej");

	test_struct->string = hej;
	test_struct->next = next_struct;
	test_struct->i = 42;
	CU_ASSERT(strcmp(test_struct->string, "hej") == 0);
	CU_ASSERT_PTR_NOT_NULL(test_struct->next);
	CU_ASSERT_EQUAL(test_struct->i, 42);

	char *next = string_duplicate(heap, "next");
	next_struct->string = next;
	next_struct->i = 12;
	CU_ASSERT(strcmp(next_struct->string, "next") == 0);
	CU_ASSERT_EQUAL(next_struct->i, 12);

	heap_destroy(heap);
}

void test_alloc_invalid_input()
{
	internal_heap_t *heap = heap_create(4096);

	CU_ASSERT_PTR_NULL(alloc(heap, 0, NULL));
	CU_ASSERT_PTR_NOT_NULL(alloc(heap, 0, "iii"));
	CU_ASSERT_PTR_NULL(alloc(heap, 1, "iii"));
	CU_ASSERT_PTR_NULL(alloc(heap, -1, NULL));
	CU_ASSERT_PTR_NULL(alloc(heap, -1, "iiod"));
	CU_ASSERT_PTR_NULL(alloc(heap, 0, "**hg"));

	heap_destroy(heap);
}

void test_struct_size()
{
	internal_heap_t *heap = heap_create(10240);

	CU_ASSERT_EQUAL(parse_format_string("**i"), sizeof(void *) + sizeof(void *) + sizeof(int));
	CU_ASSERT_EQUAL(parse_format_string("*i"), sizeof(void *) + sizeof(int));

	heap_destroy(heap);
}

// Specific function for test_page_activation()
// page_number decides if first page or first two pages are supposed to be active
void check_active_pages(internal_heap_t *heap, int page_number)
{
	for (int i = 0; i < (int)(heap->initial_size / PAGE_SIZE); i++)
	{
		page_t *current_page = heap->page_array[i];
		if (i == 0 || i == page_number)
		{
			CU_ASSERT_TRUE(current_page->active);
		}
		else
		{
			CU_ASSERT_FALSE(current_page->active);
		}
	}
}

void test_page_activation()
{
	internal_heap_t *heap = heap_create(10240);

	test_t *test_struct = alloc(heap, 0, "**i");
	next_struct_t *next_struct = alloc(heap, 0, "*i");

	test_struct->string = alloc(heap, 4 * sizeof(char), NULL);
	test_struct->next = next_struct;
	next_struct->string = alloc(heap, 5 * sizeof(char), NULL);

	// Allocated to make sure page 2 is activated
	void *big_object = alloc(heap, 2000, NULL);
	CU_ASSERT_PTR_NOT_NULL(big_object);

	stack_pointers_t *sp = calloc(1, sizeof(stack_pointers_t));

	void **pointer_array = calloc(1, sizeof(void *));
	pointer_array[0] = (void *)test_struct;

	sp->pointer_array = pointer_array;
	sp->num_of_pointers = 1;

	// Check avail_memory and used_memory before deactivation
	CU_ASSERT_EQUAL(avail_memory(heap), 10240 - (parse_format_string("**i") + 16 + parse_format_string("*i") + 32 * sizeof(char) + 2000) - 5 * sizeof(meta_t));
	CU_ASSERT_EQUAL(used_memory(heap), parse_format_string("**i") + parse_format_string("*i") + 9 * sizeof(char) + 2000);

	// Check that first and second page is active
	check_active_pages(heap, 1);

	// Deactivates pages without living objects
	page_deactivate(heap, sp);

	// Check that avail_memory and used_memory is updated after deactivation
	CU_ASSERT_EQUAL(avail_memory(heap), 10240 - (parse_format_string("**i") + 16 + parse_format_string("*i") + 32 * sizeof(char)) - 4 * sizeof(meta_t));
	CU_ASSERT_EQUAL(used_memory(heap), parse_format_string("**i") + parse_format_string("*i") + 9 * sizeof(char));

	// Check that only the first page is active
	check_active_pages(heap, 0);

	free(pointer_array);
	free(sp);
	heap_destroy(heap);
}

void test_alloc_map()
{
	internal_heap_t *heap = heap_create(4096);

	void *pointer = alloc(heap, 4, NULL);
	CU_ASSERT_PTR_NOT_NULL(pointer);

	CU_ASSERT_TRUE(heap->page_array[0]->alloc_map[1]);
	CU_ASSERT_FALSE(heap->page_array[0]->alloc_map[3]);
	CU_ASSERT_FALSE(heap->page_array[1]->alloc_map[0]);

	void *pointer2 = alloc(heap, 12, NULL);
	CU_ASSERT_PTR_NOT_NULL(pointer2);

	CU_ASSERT_TRUE(heap->page_array[0]->alloc_map[1]);
	CU_ASSERT_TRUE(heap->page_array[0]->alloc_map[3]);
	CU_ASSERT_FALSE(heap->page_array[1]->alloc_map[0]);

	heap_destroy(heap);
}

void test_used_memory()
{
	internal_heap_t *heap = heap_create(4096);
	CU_ASSERT_EQUAL(used_memory(heap), 0);

	void *pointer = alloc(heap, 4, NULL);
	CU_ASSERT_PTR_NOT_NULL(pointer);

	CU_ASSERT_EQUAL(used_memory(heap), 4);

	void *pointer2 = alloc(heap, 12, NULL);
	CU_ASSERT_PTR_NOT_NULL(pointer2);

	CU_ASSERT_EQUAL(used_memory(heap), 16);

	heap_destroy(heap);
}

void test_avail_memory()
{
	internal_heap_t *heap = heap_create(4096);
	CU_ASSERT_EQUAL(avail_memory(heap), 4096);

	void *pointer = alloc(heap, 4, NULL);
	CU_ASSERT_PTR_NOT_NULL(pointer);

	CU_ASSERT_EQUAL(avail_memory(heap), (4096 - 16 - META_DATA_SIZE));

	void *pointer2 = alloc(heap, 12, NULL);
	CU_ASSERT_PTR_NOT_NULL(pointer2);

	CU_ASSERT_EQUAL(avail_memory(heap), (4096 - 32 - (2 * META_DATA_SIZE)));

	heap_destroy(heap);
}

int main()
{
	// First we try to set up CUnit, and exit if we fail
	if (CU_initialize_registry() != CUE_SUCCESS)
		return CU_get_error();

	// We then create an empty test suite and specify the name and
	// the init and cleanup functions
	CU_pSuite my_test_suite = CU_add_suite("Project Omegalul heap tests", init_suite, clean_suite);
	if (my_test_suite == NULL)
	{
		// If the test suite could not be added, tear down CUnit and exit
		CU_cleanup_registry();
		return CU_get_error();
	}

	printf("Heap tests\n");

	// This is where we add the test functions to our test suite.
	// For each call to CU_add_test we specify the test suite, the
	// name or description of the test, and the function that runs
	// the test in question. If you want to add another test, just
	// copy a line below and change the information
	if (
		(CU_add_test(my_test_suite, "Create and Destroy", test_create_destroy) == NULL) ||
		(CU_add_test(my_test_suite, "Alloc raw", test_alloc_raw) == NULL) ||
		(CU_add_test(my_test_suite, "Alloc struct", test_alloc_struct) == NULL) ||
		(CU_add_test(my_test_suite, "Alloc with invalid input", test_alloc_invalid_input) == NULL) ||
		(CU_add_test(my_test_suite, "Total avail", test_avail_memory) == NULL) ||
		(CU_add_test(my_test_suite, "Total used", test_used_memory) == NULL) ||
		(CU_add_test(my_test_suite, "Activation", test_page_activation) == NULL) ||
		(CU_add_test(my_test_suite, "Struct size", test_struct_size) == NULL) ||
		(CU_add_test(my_test_suite, "Struct size", test_alloc_map) == NULL) ||
		0)
	{
		// If adding any of the tests fails, we tear down CUnit and exit
		CU_cleanup_registry();
		return CU_get_error();
	}

	// Set the running mode. Use CU_BRM_VERBOSE for maximum output.
	// Use CU_BRM_NORMAL to only print errors and a summary
	CU_basic_set_mode(CU_BRM_NORMAL);

	// This is where the tests are actually run!
	CU_basic_run_tests();

	// Tear down CUnit before exiting
	CU_cleanup_registry();
	return CU_get_error();
}
