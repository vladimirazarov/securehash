CC = gcc
CFLAGS = -Wall -Wextra -O2
LIBS = -lcrypto

all:
	$(CC) main.c securehash.c -o securehash $(CFLAGS) $(LIBS)

clean:
	rm -f securehash