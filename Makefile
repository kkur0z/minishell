NAME		=	minishell

SRCS		=	main.c\
				libft.c\
				input.c\
				command.c\
				env.c\
				pipe.c

OBJS 		=	$(SRCS:.c=.o)


LIBFT_DIR = libft/
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_INC = -I$(LIBFT_DIR)
LIBFT_LIB = -L$(LIBFT_DIR) -lft

# Compiler
CC			=	cc
CFLAGS = -Wall -Wextra

# Rules
all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) -lreadline $(LIBFT_LIB) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(LIBFT_INC) -c $< -o $@
	
clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re:			fclean all

.PHONY:		all clean fclean re
