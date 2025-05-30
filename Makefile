NAME		=	minishell

SRCS		=	main.c\
				command/main_utils.c\
				command/utils.c\
				command/execute.c\
				command/execute_utils.c\
				command/command.c\
				command/command_utils.c\
				command/echo_utils.c\
				command/exit_utils.c\
				command/cd_utils.c\
				command/pwd_utils.c\
				command/expr_utils.c\
				command/pipe.c\
				env/env.c\
				env/env_utils.c\
				env/env_add.c\
				env/env_remove.c\
				env/env_list_utils.c\
				env/env_pwd.c\
				env/env_node.c\
				env/env_init.c\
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

OBJ_DIR		=	objs
OBJS 		=	$(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))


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

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LIBFT_INC) -c $< -o $@

clean:
	$(RM) -r $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re:			fclean all

.PHONY:		all clean fclean re
