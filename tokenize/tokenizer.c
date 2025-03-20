/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 11:48:42 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/19 23:29:27 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"

static t_Token *new_token(char *word, t_TokenKind kind)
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
		free(word);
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
	// printf("token->word: %s\n", token->word);
	return (token);
}

static bool	is_operator(const char *str)
{
	// static char	*const operators[] = {"||", "&&", "&", ";", ";;", ";&", ";;&", "|", "|&", "(", ")", "<", ">", ">>"};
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

static bool	is_redirection(const char *str)
{
	static char	*const redirections[] = {">>", "2>", "<", ">"};
	size_t	i;
	size_t	op_len;
	
	i = 0;
	while (i < sizeof(redirections) / sizeof(*redirections))
	{
		op_len = strlen(redirections[i]);
		if (strncmp(str, redirections[i], op_len) == 0)
			return (true);
		i++;
	}
	return (false);
}

bool	is_blank(char c)
{
	return (c && strchr(" \t\n", c));
}

bool	is_metacharacter(char c)
{
	// period '.' was removed for now
	return (c && (is_blank(c) || strchr("|&;()<>", c)));
}

static bool	is_word(const char *str) {
	return (*str && !is_metacharacter(*str));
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

static t_Token	*operator(char **rest, char *line)
{
	// static char	*const operators[] = {"||", "&&", "&", ";", ";;", ";&", ";;&", "|", "|&", "(", ")", "<", ">", ">>"};
	static char	*const operators[] = {"||", "&&", "&", ";", ";;", ";&", ";;&", "|", "|&", "(", ")"};
	size_t	i;
	size_t	op_len;
	char	*op;

	i = 0;
	while (i < sizeof(operators) / sizeof(*operators))
	{
		op_len = strlen(operators[i]);
		if (strncmp(line, operators[i], op_len) == 0)
		{
			op = strndup(operators[i], op_len);
			if (!op)
				printf("strdup error\n");
			*rest = line + op_len;
			return (new_token(op, TK_OPERATOR));		
		}
		i++;
	}
	printf("Unexpected Operator\n");
	return (NULL);
}

static t_Token	*redirection(char **rest, char *line)
{
	static char	*const redirections[] = {">>", "2>", "<", ">"};
	size_t	i;
	size_t	op_len;
	char	*op;

	i = 0;
	while (i < sizeof(redirections) / sizeof(*redirections))
	{
		op_len = strlen(redirections[i]);
		if (strncmp(line, redirections[i], op_len) == 0)
		{
			op = strdup(redirections[i]);
			if (!op)
				printf("strdup error\n");
			*rest = line + op_len;
			return (new_token(op, TK_REDIRECTION));		
		}
		i++;
	}
	printf("Unexpected Operator\n");
	return (NULL);
}

int	quote_removal(char **start, char **line)
{
	char	quote;

	if (**start == '\'' || **start == '"')
	{
		quote = **start;
		(*start)++;
		*line = *start;
		while (**line && **line != quote)
			(*line)++;
		if (**line == quote)
			return (1);
		else
		{
			printf("quote not closed...\n");
			return (-1);
		}
	}
	return (0);
}

static t_Token	*word(char **rest, char *line)
{
	char		*start;
	char		*word;
	int			quote_removed;

	start = line;
	while (*line && !is_metacharacter(*line))
	{
		// line = quote_removal((char *)start, line);
		// if (*line == '\'' || *line == '"')
		// {
		// 	quote = *line;
		// 	// printf("quote: %c\n", quote);
		// 	start++;
		// 	line++;
		// 	while (*line && *line != quote)
		// 		line++;
		// 	// ToDo: error when quote is not closed
		// 	if (!*line)
		// 	{
		// 		printf("error: quote not closed...\n");
		// 		break ;
		// 	} //
		// 	if (*line == quote)
		// 		break ;
		// }
		// else
		// 	line++;
		line++;
	}
	quote_removed = quote_removal(&start, &line);
	word = strndup(start, line - start);
	if (quote_removed != 0)
		line++;
	if (word == NULL)
		printf("strndup error\n");
	*rest = line;
	return (new_token(word, TK_WORD));
}

t_Token *tokenizer(char *line)
{
	t_Token head;
	t_Token *token;

	head.next = NULL;
	token = &head;
	// i = 0;

	while (*line)
    {
		while (*line && is_blank(*line))
			line++;
        if (is_operator(line)) {
            token = token->next = operator(&line, line);
			// printf("operator\n");
		}
		else if (is_redirection(line)) {
			token = token->next = redirection(&line, line);
		}
        else if (is_word(line))
		{
            token = token->next = word(&line, line);
			// printf("word\n");
		}
		else if (head.next)
			line++;
		else
		{
			free_tokens(head.next);
			return (NULL);
		}
	}
	token->next = new_token(NULL, TK_EOF);
	// free_input(input);
	return (head.next);
}

void	display_enum(t_Token *token) {
	if (!token)
		return ;
	switch (token->kind) {
		case TK_WORD: {
			printf("TK_WORD\n");
			break ;
		}
		case TK_OPERATOR: {
			printf("TK_OPERATOR\n");
			break ;
		} case TK_REDIRECTION: {
			printf("TK_REDIRECTION\n");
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
	
	if (!!token) {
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
	printf("Token (%d)\n", i);
	printf("TokenKind: ");
	display_enum(token);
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

// int main(int argc, char *argv[]) {
// 	char	*line;
// 	t_Token	*token;

// 	(void)argv;
// 	(void)argc;
// 	while (1) {
// 		line = readline("minishell> ");
// 		if (!line)
// 		{
// 			printf("exit\n");
// 			break ;
// 		}
// 		token = tokenizer(line);
// 		show_tokens(token);
// 		free(line);
// 	}
// 	return (0);
// }
