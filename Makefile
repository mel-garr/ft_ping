
NAME = ft_ping

CC = gcc

CFLAGS = -Wall -Wextra -Werror

SRC = src/main.c src/utils.c src/parse_argumets.c src/print_error.c src/utils2.c src/host_resoltion.c src/init_socket.c src/icmp.c src/debug.c src/printer.c src/rrtc.c

OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME) -lm

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all