NAME	= puzzle1

CC		= gcc-16
CFLAGS	= -Wall -Wextra -Werror

SRCS	= main.c

all: $(NAME)

$(NAME): $(SRCS)
	$(CC) $(CFLAGS) $< -o $@ 

.PHONY: all clean

clean:
	rm -f $(NAME)