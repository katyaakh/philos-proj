NAME = philo_bonus

CC = cc
RM = rm -f

CFLAGS = -Wall -Wextra -Werror

SRCS = main_bonus.c \
       philo_bonus.c \
       thrd_start_bonus.c \
       thrd_utils_bonus.c \
       init_bonus.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re