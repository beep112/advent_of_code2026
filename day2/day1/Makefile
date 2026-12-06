CFLAGS = -Wall -Werror 
CC     = gcc $(CFLAGS)

all : main 

main: main.c main.h
	${CC} main.c -o main
# cleaning target to remove compiled programs/objects
clean :
	rm -f $(PROGRAMS) *.o
