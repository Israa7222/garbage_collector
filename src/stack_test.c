#include <CUnit/Basic.h>
#include <string.h>
#include <stdbool.h>
#include "heap.h"
#include "structs.h"
#include "stack.c"

#define PAGE_SIZE 2048
#define META_DATA_SIZE 16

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

void test_find_single()
{
	internal_heap_t *heap = heap_create(4096);
	void *pointer = alloc(heap, 4, NULL);
	int *num = alloc(heap, sizeof(int), NULL);
	*num = 42;
    puts("hej");
    stack_pointers_t *stack_pointers = find_stack_pointers(heap);
    printf("num_of_pointers: %d", stack_pointers->num_of_pointers);

    CU_ASSERT_EQUAL(stack_pointers->num_of_pointers, 2);    

	heap_destroy(heap);
}

int main()
{
	if (CU_initialize_registry() != CUE_SUCCESS)
		return CU_get_error();

	CU_pSuite my_test_suite = CU_add_suite("Project Omegalul stack-search tests", init_suite, clean_suite);
	if (my_test_suite == NULL)
	{
		// If the test suite could not be added, tear down CUnit and exit
		CU_cleanup_registry();
		return CU_get_error();
	}

	if (
		(CU_add_test(my_test_suite, "Search stack for single object on heap", test_find_single) == NULL) ||
		0)
	{
		// If adding any of the tests fails, we tear down CUnit and exit
		CU_cleanup_registry();
		return CU_get_error();
	}

	CU_basic_set_mode(CU_BRM_NORMAL);

	CU_basic_run_tests();

	CU_cleanup_registry();
	return CU_get_error();
}
