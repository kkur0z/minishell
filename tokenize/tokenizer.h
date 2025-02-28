/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/25 16:02:09 by kkurose           #+#    #+#             */
/*   Updated: 2025/02/28 13:36:50 by lchuang          ###   ########.fr       */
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

typedef	enum	e_TokenKind {
	TK_WORD,
	TK_OPERATOR,
  	TK_RESERVED,
	TK_EOF
}	t_TokenKind;

typedef struct s_Token {
  char  *word;
  t_TokenKind kind;
  struct s_Token  *next; 
} t_Token;

// char	**split_input(const char *input);
bool	is_blank(char c);
void	free_input(char **input);
void	token_error(const char *msg, char **rest, char *line);
t_Token	*tokenizer(char *line);
void	free_tokens(t_Token *token);

void	show_tokens(t_Token *token);

#endif