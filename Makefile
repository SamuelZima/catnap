CFLAGS = -Wall -Wextra

all: catnap.c
	gcc $(CFLAGS) catnap.c -o catnap

clean:
	rm -f catnap
