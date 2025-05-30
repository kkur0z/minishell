NAME		=	minishell

SRCS		=	main.c\
				main_utils.c\
				utils.c\
				execute.c\
				execute_utils.c\
				command.c\
				command_utils.c\
				echo_utils.c\
				exit_utils.c\
				cd_utils.c\
				env.c\
				env_utils.c\
				env_add.c\
				env_remove.c\
				env_list_utils.c\
				env_pwd.c\
				env_node.c\
				pwd_utils.c\
				expr_utils.c\
				env_init.c\
				pipe.c\
				tokenize/is_valid_token_sequence.c\
				tokenize/token_operator.c\
				tokenize/token_redirect.c\
				tokenize/token_word.c\
				tokenize/tokenizer_utils.c\
				tokenize/tokenizer.c\
				parse/parser.c\
				parse/parser_utils.c\
				parse/parse_redirects.c\
				redirects/heredoc_utils.c\
				redirects/heredoc.c\
				redirects/redirects_utils.c\
				redirects/redirects.c\
				expand/expand.c\
				expand/quote_removal.c\
				expand/expand_utils.c\
				expand/handle_quotes.c\
				signal/signal.c\
				signal/signal_child.c


OBJS 		=	$(SRCS:.c=.o)


LIBFT_DIR = libft/
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_INC = -I$(LIBFT_DIR)
LIBFT_LIB = -L$(LIBFT_DIR) -lft

# Compiler
CC			=	cc
CFLAGS = -Wall -Wextra -Werror

# Rules
all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) -lreadline $(LIBFT_LIB) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

%.o: %.c
	$(CC) $(CFLAGS) $(LIBFT_INC) -c $< -o $@
	
clean:
	$(RM) $(OBJS)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re:			fclean all

.PHONY:		all clean fclean re
