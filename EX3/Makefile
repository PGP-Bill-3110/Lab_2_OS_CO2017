CC = gcc
CFLAGS = -Wall -pthread -lrt

all: two_way_mq

two_way_mq: two_way_mq.c
	$(CC) $(CFLAGS) -o two_way_mq two_way_mq.c

clean:
	rm -f two_way_mq
