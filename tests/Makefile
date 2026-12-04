NAME = libft_tests
ifeq ($(origin CC), default)
CC = gcc
endif
CFLAGS ?= -Wall -Wextra -Werror
LIBFT = ../libft.a
SRCS = tester.c test_chars.c test_memory.c test_strings.c test_output.c test_lists.c

all: $(NAME)

$(NAME): $(SRCS) tester.h $(LIBFT)
	$(CC) $(CFLAGS) -I../libft/include $(SRCS) $(LIBFT) -o $(NAME)

run: all
	./$(NAME)

clean:
	rm -f $(NAME) edge_cases

.PHONY: all run clean
