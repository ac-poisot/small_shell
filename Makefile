CFLAGS = -std=c99 -Wall -Wextra -pedantic -g
CC = gcc

main: main.o
	$(CC) -o main main.o

test: generic_c.o test_generic.o
	$(CC) -o test generic_c.o test_generic.o


# pour m'execution principale
main.o: main.c
	$(CC) -c $(CFLAGS) main.c

generic_c.o : commands/g_command.c
	$(CC) -c $(CFLAGS) commands/g_command.c

# pour les tests
test_generic.o: tests/test_generic.c
	$(CC) -c $(CFLAGS) tests/test_generic.c

clean:
	rm -f main test *.o

run: main
	./main

run_test: test
	./test