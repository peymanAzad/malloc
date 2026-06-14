CFLAGS=-Wall -Wextra -Werror -std=c11 -pedantic -ggdb

malloc: main.c malloc.c malloc.h
	$(CC) $(CFLAGS) -o malloc main.c malloc.c
