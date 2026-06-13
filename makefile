CC = gcc
OBJ = main.o interface.o gameplay.o input.o linkedList.o
EXEC = traffic
CFLAGS = -Wall -Werror -ansi -pedantic -g

$(EXEC) : $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

main.o : main.c
	$(CC) $(CFLAGS) main.c -c

interface.o : interface.c
	$(CC) $(CFLAGS) interface.c -c

gameplay.o : gameplay.c
	$(CC) $(CFLAGS) gameplay.c -c

input.o : input.c
	$(CC) $(CFLAGS) input.c -c

linkedList.o : linkedList.c
	$(CC) $(CFLAGS) linkedList.c -c
		
clean : 
	rm $(EXEC) $(OBJ)