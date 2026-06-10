NAME = codexion
CC = cc
CFLAGS = -Wall -Werror -Wextra -pthread -fsanitize=thread


SRCS =		main.c \
			utils.c \
			initializer.c \
			start_routine.c \
			actions.c \
			time.c \
			monitor.c \
			fifo.c \
			edf.c \


MY_OBJS = $(SRCS:.c=.o )
TEST_OBJS = $(TEST_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(MY_OBJS)
	$(CC) $(CFLAGS) $(MY_OBJS) -o $(NAME)



%.o:%.c
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f $(MY_OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
