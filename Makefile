CFLAGS=-c -g -Wall
CC=gcc

all: client server

client: Bank_Client.o
	$(CC) -o client Bank_Client.o

server: Bank_Server.o
	$(CC) -o server Bank_Server.o

clean:
	rm -f *.o client server

%.o: %.c
	$(CC) $(CFLAGS) -o $@ $<