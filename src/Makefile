CC         	= gcc
CFLAGS     	= -Wall -Wextra -g
CUNIT_LINK 	= -lcunit
LDFLAGS		= -lm
COVERAGE   = -fprofile-arcs -ftest-coverage
VALG_ARGS  	= --leak-check=full
RM_FLAGS	= -rf 
RM_TYPES	= *.o *.exe vgcore.* *.out *.gch *.gcda *.gcno *.css *.html *.info

### HASH TABLE ###
gc.o: gc.c gc.h
	$(CC) $(CFLAGS) $? -c

heap_test.o: heap_test.c
	$(CC) $(CFLAGS) $< -c

heap.o: heap.c heap.h
	$(CC) $(CFLAGS) $< -c

heap_test: heap_test.o heap.o
	$(CC) $(CFLAGS) $(LDFLAGS) $? $(CUNIT_LINK) -o $@.out

heap_memtest: heap_test
	valgrind $(VALG_ARGS) ./$<.out

heap_gcov: heap_test.c heap.c
	$(CC) $(CFLAGS) $(COVERAGE) $? $(CUNIT_LINK) -o $@.out
	./heap_gcov.out
	gcovr -r . --html-details coverage.html

all: heap.o
	
all_test: heap_test
	./heap_test.out

all_memtest: heap_memtest

all_gcov: heap_gcov

clean:
	rm $(RM_FLAGS) $(RM_TYPES)

