CC = $(CROSS_COMPILE)gcc
CFLAGS = -Wall -Werror

default: writer

writer: writer.o
	$(CC) $(CFLAGS) -o writer writer.o

writer.o: writer.c
	$(CC) $(CFLAGS) -c writer.c

clean:
	rm -f writer writer.o
