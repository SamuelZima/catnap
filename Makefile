CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Werror

all: catnap.c
	$(CC) $(CFLAGS) catnap.c -o catnap

clean:
	rm -f catnap

release: catnap.c
	zig cc -O2 -target x86_64-linux-musl   catnap.c -o dist/catnap-linux-x86_64
	zig cc -O2 -target aarch64-linux-musl  catnap.c -o dist/catnap-linux-arm64
	zig cc -O2 -target x86_64-macos        catnap.c -o dist/catnap-macos-x86_64
	zig cc -O2 -target aarch64-macos       catnap.c -o dist/catnap-macos-arm64
	zig cc -O2 -target x86_64-windows-gnu  catnap.c -o dist/catnap-windows-x86_64.exe

.PHONY: all clean release
