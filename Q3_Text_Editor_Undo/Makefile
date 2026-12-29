CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

all: editor_array editor_linked

stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c -o stack.o

stack_linked.o: stack_linked.c stack.h
	$(CC) $(CFLAGS) -c stack_linked.c -o stack_linked.o

main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c -o main.o

editor_array: stack.o main.o
	$(CC) $(CFLAGS) stack.o main.o -o editor_array

editor_linked: stack_linked.o main.o
	$(CC) $(CFLAGS) stack_linked.o main.o -o editor_linked

clean:
	rm -f *.o editor_array editor_linked editor_array.exe editor_linked.exe
