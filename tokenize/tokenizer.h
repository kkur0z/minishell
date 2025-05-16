/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 16:02:09 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 00:01:07 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TOKENIZER_H
# define TOKENIZER_H

# include <readline/history.h>
# include <readline/readline.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <unistd.h>
# include <stdbool.h>
# include <string.h>

# define SINGLE_QUOTE '\''
# define DOUBLE_QUOTE '"'

typedef enum e_TokenKind
{
	TK_WORD,
	TK_OPERATOR,
	TK_REDIRECTION,
	TK_RESERVED,
	TK_EOF
}	t_TokenKind;

typedef struct s_Token
{
	char			*word;
	t_TokenKind		kind;
	char			quote_type;
	struct s_Token	*next;
}	t_Token;

// tokenizer_utils
t_Token	*new_token(char *word, t_TokenKind kind, char quote_type);
bool	is_blank(char c);
bool	is_metacharacter(char c);
int		token_counter(t_Token *current, t_TokenKind tk_kind);
void	free_tokens(t_Token *token);
bool	is_valid_token_sequence(t_Token *tokens, int tk_counter);

// token_operator.c
bool	is_operator(const char *str);
t_Token	*operator(char **rest, char *line);

// token_redirect.c
bool	is_redirection(const char *str);
t_Token	*redirection(char **rest, char *line);

// token_word.c
bool	is_word(const char *str);
t_Token	*word(char **rest, char *line);

t_Token	*tokenizer(char *line);

#endif