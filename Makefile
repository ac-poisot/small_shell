CFLAGS = -std=c99 -Wall -Wextra -pedantic -g -fsanitize=address,undefined
CC = gcc

# Liste complète des objets pour ne rien oublier
OBJS = main.o commands/g_command.o commands/myinfo.o commands/myenv.o commands/mymaps.o commands/mydump.o commands/mylof.o commands/mydelexe.o

# Règle pour générer l'exécutable principal 'main'
build: $(OBJS)
	$(CC) $(CFLAGS) -o main $(OBJS) -lreadline

# Règle pour générer l’exécutable de tests
test: commands/g_command.o tests/test_generic.o
	$(CC) $(CFLAGS) -o test commands/g_command.o tests/test_generic.o

# Compilation des fichiers sources
main.o: main.c commands/g_command.h commands/myinfo.h
	$(CC) -c $(CFLAGS) main.c

commands/g_command.o: commands/g_command.c commands/g_command.h commands/myinfo.h
	$(CC) -c $(CFLAGS) -o commands/g_command.o commands/g_command.c

commands/myinfo.o: commands/myinfo.c commands/myinfo.h
	$(CC) -c $(CFLAGS) -o commands/myinfo.o commands/myinfo.c

commands/myenv.o: commands/myenv.c commands/myenv.h
	$(CC) -c $(CFLAGS) -o commands/myenv.o commands/myenv.c

commands/mymaps.o: commands/mymaps.c commands/mymaps.h
	$(CC) $(CFLAGS) -c commands/mymaps.c -o commands/mymaps.o

commands/mydump.o: commands/mydump.c commands/mydump.h
	$(CC) $(CFLAGS) -c commands/mydump.c -o commands/mydump.o

commands/mylof.o: commands/mylof.c commands/mylof.h
	$(CC) $(CFLAGS) -c commands/mylof.c -o commands/mylof.o
commands/mydelexe.o: commands/mydelexe.c commands/mydelexe.h
	$(CC) $(CFLAGS) -c commands/mydelexe.c -o commands/mydelexe.o

tests/test_generic.o: tests/test_generic.c commands/g_command.h
	$(CC) -c $(CFLAGS) tests/test_generic.c

clean:
	rm -f main test *.o commands/*.o tests/*.o

run: main
	./main

run_test: test
	./test