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

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	READLINE ?= apple
else
	READLINE ?= linux
endif

ifeq ($(READLINE),apple)
	READLINE_INC = -DREADLINE_APPLE
	READLINE_LIB = -lreadline
else ifeq ($(READLINE),brew)
	BREW_READLINE_PREFIX ?= $(shell brew --prefix readline 2>/dev/null)
	ifeq ($(BREW_READLINE_PREFIX),)
		$(error Homebrew readline was not found. Install it or set BREW_READLINE_PREFIX=/path/to/readline)
	endif
	READLINE_INC = -I$(BREW_READLINE_PREFIX)/include
	READLINE_LIB = -L$(BREW_READLINE_PREFIX)/lib -lreadline
else ifeq ($(READLINE),linux)
	READLINE_INC =
	READLINE_LIB = -lreadline
else
	$(error Unknown READLINE option "$(READLINE)". Use apple, brew, or linux)
endif

# Rules
all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJS) $(READLINE_LIB) $(LIBFT_LIB) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LIBFT_INC) $(READLINE_INC) -c $< -o $@

clean:
	$(RM) -r $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re:			fclean all

.PHONY:		all clean fclean re
