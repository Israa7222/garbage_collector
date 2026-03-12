CC         	= gcc
CFLAGS     	= -Wall -Wextra -g
CUNIT_LINK 	= -lcunit
LDFLAGS		= -lm
COVERAGE   = -fprofile-arcs -ftest-coverage
VALG_ARGS  	= --leak-check=full
RM_FLAGS	= -rf 
RM_TYPES	= *.o *.exe vgcore.* *.out *.gch *.gcda *.gcno *.css *.html *.info
TEST_DIR 	= test
CODE_DIR 	= src

test: $(TEST_DIR)/unit_tests.o $(CODE_DIR)/gc.o $(CODE_DIR)/heap.o $(CODE_DIR)/gc.h 
	$(MAKE) -C $(TEST_DIR) unit_tests.o
	$(MAKE) -C $(CODE_DIR) gc.o
	$(MAKE) -C $(CODE_DIR) heap.o
	$(CC) $(CFLAGS) $(LDFLAGS) $^ $(CUNIT_LINK) -o $(TEST_DIR)/$@.out

memtest: test
	valgrind $(VALG_ARGS) ./$(TEST_DIR)/$<.out

all:
	$(MAKE) -C $(CODE_DIR) all

all_test: 
	$(MAKE) -C $(CODE_DIR) all_test

all_memtest: memtest
	$(MAKE) -C $(CODE_DIR) all_memtest

all_gcov:
	$(MAKE) -C $(CODE_DIR) all_gcov

clean:
	rm $(RM_FLAGS) $(RM_TYPES)
	$(MAKE) -C $(CODE_DIR) clean
	$(MAKE) -C $(TEST_DIR) clean