/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 11:48:42 by kkurose           #+#    #+#             */
/*   Updated: 2025/02/19 22:49:43 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"

void free_tokens(t_Token *token);

t_Token *new_token(char *word, t_TokenKind kind)
{
	t_Token *token;

	token = (t_Token *)malloc(sizeof(t_Token));
	if (!token)
	{
		perror("new token generation failed\n");
		exit(EXIT_FAILURE);
	}
	if (word)
	{
		token->word = strdup(word);
		if (!token->word)
		{
			free(token);
			perror("word allocation failed\n");
			exit(EXIT_FAILURE);
		}
	}
	else
		token->word = NULL;
	token->kind = kind;
	token->next = NULL;
	return (token);
}

bool	is_operator(const char *str)
{
	static char	*const operators[] = {"||", "&&", "&", ";", ";;", ";&", ";;&", "|", "|&", "(", ")"};
	size_t	i;
	size_t	op_len;

	i = 0;
	while (i < sizeof(operators) / sizeof(*operators))
	{
		op_len = strlen(operators[i]);
		if (strncmp(str, operators[i], op_len) == 0)
			return (true);
		i++;
	}
	return (false);
}

bool	is_blank(char c)
{
	return (c && strchr(" \t\n", c));
}

bool	is_metacharater(char c)
{
	return (c && (is_blank(c) || strchr("|&;()<>.", c)));
}

bool	is_word(const char *str) {
	return (*str && !is_metacharater(*str));
}

void free_input(char **input)
{
	int i;
	
	if (!input)
        return;
    i = 0;
    while (input[i])
    {
        free(input[i]);
        i++;
    }
    free(input);
}

t_Token *tokenizer(char *line)
{
	t_Token head;
	t_Token *token;
	char **input;
	size_t i;

	input = ft_split(line);
	if (!input)
		return NULL;
	head.next = NULL;
	token = &head;
	i = 0;

	while (input[i])
    {
        if (is_operator(input[i])) {
            token = token->next = new_token(input[i], TK_OPERATOR);
			printf("operator\n");
		}
        else if (is_word(input[i]))
            token = token->next = new_token(input[i], TK_WORD);
		else
		{
			// printf("Unexpected Token\n");
			free_input(input);
			free_tokens(head.next);
			// break ;
		}
		i++;
	}
	token->next = new_token(NULL, TK_EOF);
	free_input(input);
	return (head.next);
}

void	display_enum(t_Token *token) {
	switch (token->kind) {
		case TK_WORD: {
			printf("TK_WORD\n");
			break ;
		} case TK_OPERATOR: {
			printf("TK_OPERATOR\n");
			break ;
		} case TK_RESERVED: {
			printf("TK_RESERVED\n");
			break ;
		} case TK_EOF: {
			printf("TK_EOF\n");
			break ;
		}
	} return ;
}

void	show_tokens(t_Token *token) {
	int i = 0;
	
	if (token == NULL) {
		printf("No token\n");
		return ;
	}
	while (token->kind != TK_EOF) {
		printf("Token (%d)\n", i);
		printf("TokenKind: ");
		display_enum(token);
		printf("TokenWord: ");
		printf("%s\n", token->word);
		printf("\n");
		i++;
		token = token->next;
	}
}

void free_tokens(t_Token *token)
{
    t_Token *next;

    while (token)
    {
        next = token->next;
        free(token->word);
        free(token);
        token = next;
    }
}

int main(int argc, char *argv[]) {
	char	*line;
	t_Token	*token;

	(void)argv;
	(void)argc;
	while (1) {
		line = readline("minishell> ");
		if (!line)
		{
			printf("exit\n");
			break ;
		}
		token = tokenizer(line);
		show_tokens(token);
		free(line);
	}
	return (0);
}
