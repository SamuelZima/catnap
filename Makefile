CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Werror

all: catnap.c
	$(CC) $(CFLAGS) catnap.c -o catnap

clean:
	rm -f catnap
