CFLAGS = -std=c99 -Wall -Wextra -pedantic -g
CC = gcc

OBJS = main.o commands/g_command.o commands/myinfo.o commands/myenv.o

# Règle pour générer l’exécutable principal 'main'
main: $(OBJS)
	$(CC) -o main $(OBJS)

# Règle pour générer l’exécutable de tests
test: commands/g_command.o tests/test_generic.o
	$(CC) -o test commands/g_command.o tests/test_generic.o

# Compilation de main.c en main.o
main.o: main.c commands/g_command.h commands/myinfo.h
	$(CC) -c $(CFLAGS) main.c

# Compilation de g_command.o DANS le dossier commands/
commands/g_command.o: commands/g_command.c commands/g_command.h commands/myinfo.h
	$(CC) -c $(CFLAGS) -o commands/g_command.o commands/g_command.c

# Compilation de myinfo.c en myinfo.o
commands/myinfo.o: commands/myinfo.c commands/myinfo.h
	$(CC) -c $(CFLAGS) -o commands/myinfo.o commands/myinfo.c

commands/myenv.o: commands/myenv.c commands/myenv.h
	$(CC) -c $(CFLAGS) -o commands/myenv.o commands/myenv.c

# Compilation de test_generic.c en test_generic.o
tests/test_generic.o: tests/test_generic.c commands/g_command.h
	$(CC) -c $(CFLAGS) tests/test_generic.c

clean:
	rm -f main test *.o

run: main
	./main

run_test: test
	./test
