/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 16:02:09 by kkurose           #+#    #+#             */
/*   Updated: 2025/04/30 00:10:29 by kkurose          ###   ########.fr       */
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

typedef	enum	e_TokenKind {
	TK_WORD,
	TK_OPERATOR,
	TK_REDIRECTION,
  	TK_RESERVED,
	TK_EOF
}	t_TokenKind;

typedef struct s_Token {
	char  			*word;
	t_TokenKind 	kind;
	char			quote_type;
	struct s_Token  *next; 
}	t_Token;

// char	**split_input(const char *input);
bool	is_blank(char c);
void	free_input(char **input);
void	token_error(const char *msg, char **rest, char *line);
t_Token	*tokenizer(char *line);
void	free_tokens(t_Token *token);

void	show_tokens(t_Token *token);
char	**free_strs(char **strs, size_t i);

bool	is_metacharacter(char c);

// utils
int	token_counter(t_Token *current, t_TokenKind tk_kind);

// is_valid_token_sequence
bool	is_valid_token_sequence(t_Token *tokens, int tk_counter);

// To be remeoved
void	show_tokens(t_Token *token);
#endif