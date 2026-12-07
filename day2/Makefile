CFLAGS = -Wall -Werror 
CC     = gcc $(CFLAGS)

all : test input

main: day2.c day2.h
	${CC} day2.c -o day2 

############################################################
# testing targets
testing/%.o : %.c testing/testing.h testing/testing_parse.h
	$(CC) -c testing/$<

testing/tester: testing/testing_main.o testing/testing_funcs.o testing/testing_util.o testing/testing_parse.o 
	$(CC) -o $@ $^

test: testing/tester
	./testing/tester data/tests.md

input: main
	./day2 input2.txt
# cleaning target to remove compiled programs/objects
clean :
	rm -rf day2 *.o testing/tester testing/*.o test-outputs
