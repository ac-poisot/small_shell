CFLAGS = -std=c99 -Wall -Wextra -pedantic -g -fsanitize=address,undefined
CC = gcc

main: main.o g_command.o
	$(CC) $(CFLAGS) -o main main.o g_command.o

test: g_command.o test_generic.o
	$(CC) $(CFLAGS) -o test g_command.o test_generic.o


# pour m'execution principale
main.o: main.c commands/g_command.h
	$(CC) -c $(CFLAGS) main.c

g_command.o : commands/g_command.c commands/g_command.h
	$(CC) -c $(CFLAGS) commands/g_command.c

# pour les tests
test_generic.o: tests/test_generic.c commands/g_command.h
	$(CC) -c $(CFLAGS) tests/test_generic.c

clean:
	rm -f main test *.o

run: main
	./main

run_test: test
	./test