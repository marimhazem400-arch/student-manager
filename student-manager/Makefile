
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

all: students

students: main.o student.o
	$(CC) $(CFLAGS) main.o student.o -o students

main.o: main.c student.h
	$(CC) $(CFLAGS) -c main.c -o main.o

student.o: student.c student.h
	$(CC) $(CFLAGS) -c student.c -o student.o

run: students
	./students

clean:
	rm -f *.o students

.PHONY: all run clean
