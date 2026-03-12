#include <CUnit/Basic.h>
#include <string.h>
#include <stdbool.h>
#include "../src/gc.h"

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
	heap_t *heap = h_init(9000, true, 90);
	CU_ASSERT_PTR_NOT_NULL(heap);
	h_delete(heap);
}

void test_delete_dbg()
{
}

void test_gc()
{
}

void test_gc_dbg()
{
}

void test_alloc_raw()
{
	heap_t *heap = h_init(4096, true, 90);
	void *pointer = h_alloc_data(heap, 4);
	CU_ASSERT_PTR_NOT_NULL(pointer);

	int *num = h_alloc_data(heap, sizeof(int));
	*num = 42;
	CU_ASSERT_EQUAL(*num, 42);

	h_delete(heap);
}

void test_alloc_struct()
{
	heap_t *heap = h_init(4096, true, 90);

	test_t *test_struct = h_alloc_struct(heap, "**i");
	next_struct_t *next_struct = h_alloc_struct(heap, "*i");

	CU_ASSERT_PTR_NOT_NULL(test_struct);
	CU_ASSERT_PTR_NOT_NULL(next_struct);

	char *hej = h_str_dup(heap, "hej");

	test_struct->string = hej;
	test_struct->next = next_struct;
	test_struct->i = 42;
	CU_ASSERT(strcmp(test_struct->string, "hej") == 0);
	CU_ASSERT_PTR_NOT_NULL(test_struct->next);
	CU_ASSERT_EQUAL(test_struct->i, 42);

	char *next = h_str_dup(heap, "next");
	next_struct->string = next;
	next_struct->i = 12;
	CU_ASSERT(strcmp(next_struct->string, "next") == 0);
	CU_ASSERT_EQUAL(next_struct->i, 12);

	h_delete(heap);
}

void test_alloc_invalid_input()
{
	heap_t *heap = h_init(4096, true, 60);

	CU_ASSERT_PTR_NULL(h_alloc_data(heap, 0));
	CU_ASSERT_PTR_NULL(h_alloc_data(heap, -1));
	CU_ASSERT_PTR_NULL(h_alloc_struct(heap, NULL));
	CU_ASSERT_PTR_NULL(h_alloc_struct(heap, "iiof"));
	CU_ASSERT_PTR_NOT_NULL(h_alloc_data(heap, 1));
	CU_ASSERT_PTR_NOT_NULL(h_alloc_struct(heap, "i**"));

	h_delete(heap);
}

void test_struct_size()
{
	// internal_heap_t *heap = heap_create(10240);

	// CU_ASSERT_EQUAL(parse_format_string("**i"), sizeof(void *) + sizeof(void *) + sizeof(int));
	// CU_ASSERT_EQUAL(parse_format_string("*i"), sizeof(void *) + sizeof(int));

	// heap_destroy(heap);
}

void test_used_memory()
{
	// internal_heap_t *heap = heap_create(4096);
	// CU_ASSERT_EQUAL(used_memory(heap), 0);

	// void *pointer = alloc(heap, 4, NULL);
	// CU_ASSERT_PTR_NOT_NULL(pointer);

	// CU_ASSERT_EQUAL(used_memory(heap), 4);

	// void *pointer2 = alloc(heap, 12, NULL);
	// CU_ASSERT_PTR_NOT_NULL(pointer2);

	// CU_ASSERT_EQUAL(used_memory(heap), 16);

	// heap_destroy(heap);
}

void test_avail_memory()
{
	// internal_heap_t *heap = heap_create(4096);
	// CU_ASSERT_EQUAL(avail_memory(heap), 4096);

	// void *pointer = alloc(heap, 4, NULL);
	// CU_ASSERT_PTR_NOT_NULL(pointer);

	// CU_ASSERT_EQUAL(avail_memory(heap), (4096 - 4 - META_DATA_SIZE));

	// void *pointer2 = alloc(heap, 12, NULL);
	// CU_ASSERT_PTR_NOT_NULL(pointer2);

	// CU_ASSERT_EQUAL(avail_memory(heap), (4096 - 16 - (2 * META_DATA_SIZE)));

	// heap_destroy(heap);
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
		(CU_add_test(my_test_suite, "Alloc raw data", test_alloc_raw) == NULL) ||
		(CU_add_test(my_test_suite, "Alloc struct", test_alloc_struct) == NULL) ||
		(CU_add_test(my_test_suite, "Alloc invalid input", test_alloc_invalid_input) == NULL) ||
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