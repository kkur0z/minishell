/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 11:48:42 by kkurose           #+#    #+#             */
/*   Updated: 2025/04/28 17:31:44 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_Token *new_token(char *word, t_TokenKind kind, char quote_type)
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
	token->quote_type = quote_type;
	token->next = NULL;
	return (token);
}

static bool	is_operator(const char *str)
{
	// static char	*const operators[] = {"||", "&&", "&", ";", ";;", ";&", ";;&", "|", "|&", "(", ")", "<", ">", ">>"};
	static char	*const operators[] = {"||", "&&", "&", ";;", ";&", ";;&", "|&", "|", ";", "(", ")"};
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
	static char	*const redirections[] = {"<<", ">>", "2>", "<", ">"};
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
	static char	*const operators[] = {"||", "&&", "&", ";;", ";&", ";;&", "|&", "|", ";", "(", ")"};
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
			return (new_token(op, TK_OPERATOR, '\0'));		
		}
		i++;
	}
	printf("Unexpected Operator\n");
	return (NULL);
}

static t_Token	*redirection(char **rest, char *line)
{
	static char	*const redirections[] = {"<<", ">>", "2>", "<", ">"};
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
			return (new_token(op, TK_REDIRECTION, '\0'));		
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

char	*find_next_quote(char *line)
{
    char	quote_encountered;
	
	if (*line != SINGLE_QUOTE && *line != DOUBLE_QUOTE)
		return (NULL);
	else {
		quote_encountered = *line;
		line++;
		while (*line && *line != quote_encountered)
			line++;
		if (!*line)
		{
			ft_putstr_fd("Error: unclosed quote", STDERR_FILENO);
			return (NULL);
		}
		return (++line);
	}
}

static t_Token	*word(char **rest, char *line)
{
	char		*start;
	char		*end;
	char		*word;
	char		*next;

	start = line;
	while (*line && !is_metacharacter(*line))
	{
		if (*line == SINGLE_QUOTE || *line == DOUBLE_QUOTE)
		{
			next = find_next_quote(line);
			if (!next)
				return (NULL);
			line = next;
		}
		else
			line++;
    }
	end = line;
	word = strndup(start, end - start);
	if (word == NULL)
		printf("strndup error\n");
	*rest = end;
	return (new_token(word, TK_WORD, '\0'));
}

int	token_counter(t_Token *current, t_TokenKind tk_kind)
{
	int		tk_count;
	
	if (!current)
		return (0);
	tk_count = 0;
	while (current && current->kind != TK_EOF)
	{
		if ((tk_kind && current->kind == tk_kind) || tk_kind == TK_EOF)
			tk_count++;
		current = current->next;
	}
	return (tk_count);
}

t_Token *tokenizer(char *line)
{
	t_Token head;
	t_Token *token;

	head.next = NULL;
	token = &head;

	while (*line)
    {
		while (*line && is_blank(*line))
			line++;
        if (is_operator(line))
            token = token->next = operator(&line, line);
		else if (is_redirection(line))
			token = token->next = redirection(&line, line);
        else if (is_word(line))
		{
            token = token->next = word(&line, line);
			if (token == NULL)
			{
				free_tokens(head.next);
				return (NULL);
			}
		}
		else if (head.next)
			line++;
		else
		{
			free_tokens(head.next);
			return (NULL);
		}
	}
	token->next = new_token(NULL, TK_EOF, '\0');
	// free_input(input);
	// printf("tk_count: %d\n", token_counter(head.next));
	if (is_valid_token_sequence(head.next, token_counter(head.next, TK_EOF)) == false)
	{
		free_tokens(head.next);
		return (NULL);
	}
	return (head.next);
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
