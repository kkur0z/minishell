NAME		=	minishell

SRCS		=	main.c\
				libft.c\
				input.c\
				command.c\
				env.c\
				pipe.c

OBJS 		=	$(SRCS:.c=.o)

# Compiler
CC			=	cc
CFLAGS = -Wall -Wextra

# Rules
all: $(NAME)

$(NAME):	$(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -lreadline -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re:			fclean all

.PHONY:		all clean fclean re
