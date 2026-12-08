CFLAGS = -Wall -Werror 
CC     = gcc $(CFLAGS)

all : input test memcheck

main: day3.c day3.h
	${CC} day3.c -o day3

############################################################
# testing targets
testing/%.o : %.c testing/testing.h testing/testing_parse.h
	$(CC) -c testing/$<

testing/tester: testing/testing_main.o testing/testing_funcs.o testing/testing_util.o testing/testing_parse.o 
	$(CC) -o $@ $^

test: testing/tester
	./testing/tester data/tests.md
memcheck: main
	valgrind ./day3 input3.txt

input: main
	./day3 input3.txt
# cleaning target to remove compiled programs/objects
clean :
	rm -rf day3 *.o testing/tester testing/*.o test-outputs
