CC = gcc
CFLAGS = -Wall -Wextra -pthread

all: rwlock condvar

rwlock: rwlock.c
	$(CC) $(CFLAGS) rwlock.c -o rwlock

condvar: condvar.c
	$(CC) $(CFLAGS) condvar.c -o condvar

clean:
	rm -f rwlock condvar

.PHONY: all clean
