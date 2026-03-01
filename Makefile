NAME = pipex

CC = cc
CFLAGS = -Wall -Wextra -Werror

LIBPATH = libft
LIBFT = $(LIBPATH)/libft.a

SRCS = pipex.c pipex_utils.c wait.c
OBJS = $(SRCS:.c=.o)

HEADERS = pipex.h

RM = rm -f

all: $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBPATH)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBPATH) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBPATH) fclean

re: fclean all

.PHONY: all clean fclean re
