CFLAGS = -std=c99 -Wall -Wextra -pedantic -g
CC = gcc

main: main.o
	$(CC) -o main main.o

test: generic_c.o
	$(CC) -o test generic_c.o


main.o: main.c
	$(CC) -c $(CFLAGS) main.c99

generic_c.o : commande/generic_command.c commande/generic_command.h
	$(CC) -c $(CFLAGS) commande/generic_command.c


clean:
	rm -f main test *.o

run: main
	./main

test: test
	./test