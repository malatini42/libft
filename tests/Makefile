NAME = edge_cases
CC = clang
CFLAGS = -Wall -Wextra -Werror
LIBFT = ../libft.a

all: $(NAME)

$(NAME): edge_cases.c $(LIBFT)
	$(CC) $(CFLAGS) -I../libft/include edge_cases.c $(LIBFT) -o $(NAME)

run: all
	./$(NAME)

clean:
	rm -f $(NAME)

.PHONY: all run clean
