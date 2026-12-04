NAME = libftprintf.a
CC = cc
CFLACGS = -Wall -Wextra -Werror
CINCLUDE = -MMD -MP
FILES = ft_printf.c ft_printf_utils.c
OBJS = $(FILES:.c=.o)
DEPS = $(FILES:.c=.d)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $@ $^

%.o: %.c
	$(CC) $(CFLAGS) $(CINCLUDE) -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re

-include $(DEPS)
