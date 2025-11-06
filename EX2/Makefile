CC = gcc
CFLAGS = -Wall -pthread

all: sum_serial sum_multi-thread

sum_serial: sum_serial.c
	$(CC) $(CFLAGS) sum_serial.c -o sum_serial

sum_multi-thread: sum_multi-thread.c
	$(CC) $(CFLAGS) sum_multi-thread.c -o sum_thread

clean:
	rm -f sum_serial sum_thread
