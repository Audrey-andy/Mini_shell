CC = gcc
CFLAGS = -Wall -Wextra -g -I.

SRC = $(shell find . -name "*.c" -not -name "myls.c" -not -name "myps.c")
OBJ = $(SRC:.c=.o)

all: mysh myls myps

mysh: $(OBJ)
	$(CC) $(CFLAGS) -o mysh $(OBJ)

myls: myls.c
	$(CC) $(CFLAGS) -o myls myls.c

myps: myps.c
	$(CC) $(CFLAGS) -o myps myps.c

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)
	rm -f myls.o myps.o

fclean: clean
	rm -f mysh myls myps

re: fclean all

.PHONY: all clean fclean re