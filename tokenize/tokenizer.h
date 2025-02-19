
#ifndef TOKENIZER_H
# define TOKENIZER_H

# include "../minishell.h"
# include <stdbool.h>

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

char	**split_input(const char *input);
bool	is_blank(char c);
void	free_input(char **input);

#endif