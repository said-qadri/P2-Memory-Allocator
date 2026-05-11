CC=gcc
CFLAGS=-Wall -Wextra -g

SRC=src/alloc.c

all: test_malloc test_calloc test_realloc test_free test_free_list test_alignment test_split test_coalesce test_best_fit test_worst_fit test_next_fit

test_malloc:
	$(CC) $(CFLAGS) $(SRC) test/test_malloc.c -o test_malloc

test_calloc:
	$(CC) $(CFLAGS) $(SRC) test/test_calloc.c -o test_calloc

test_realloc:
	$(CC) $(CFLAGS) $(SRC) test/test_realloc.c -o test_realloc

test_free:
	$(CC) $(CFLAGS) $(SRC) test/test_free.c -o test_free

test_free_list:
	$(CC) $(CFLAGS) $(SRC) test/test_free_list.c -o test_free_list

test_alignment:
	$(CC) $(CFLAGS) $(SRC) test/test_alignment.c -o test_alignment

test_split:
	$(CC) $(CFLAGS) $(SRC) test/test_split.c -o test_split

test_coalesce:
	$(CC) $(CFLAGS) $(SRC) test/test_coalesce.c -o test_coalesce

test_best_fit:
	$(CC) $(CFLAGS) $(SRC) test/test_best_fit.c -o test_best_fit

test_worst_fit:
	$(CC) $(CFLAGS) $(SRC) test/test_worst_fit.c -o test_worst_fit

test_next_fit:
	$(CC) $(CFLAGS) $(SRC) test/test_next_fit.c -o test_next_fit

clean:
	rm -f test_*