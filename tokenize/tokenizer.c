/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 11:48:42 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/16 19:39:21 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_Token	*new_token(char *word, t_TokenKind kind, char quote_type)
{
	t_Token	*token;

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

static const char	*get_operator(size_t i)
{
	if (i == 0)
		return ("||");
	if (i == 1)
		return ("&&");
	if (i == 2)
		return ("&");
	if (i == 3)
		return (";;");
	if (i == 4)
		return (";&");
	if (i == 5)
		return (";;&");
	if (i == 6)
		return ("|&");
	if (i == 7)
		return ("|");
	if (i == 8)
		return (";");
	if (i == 9)
		return ("(");
	if (i == 10)
		return (")");
	return (NULL);
}

static bool	is_operator(const char *str)
{
	size_t		i;
	size_t		op_len;
	const char	*op;

	i = 0;
	while (get_operator(i))
	{
		op = get_operator(i);
		op_len = ft_strlen(op);
		if (strncmp(str, op, op_len) == 0)
			return (true);
		i++;
	}
	return (false);
}

static const char	*get_redir_symbol(size_t i)
{
	if (i == 0)
		return ("<<");
	if (i == 1)
		return (">>");
	if (i == 2)
		return ("2>");
	if (i == 3)
		return ("<");
	if (i == 4)
		return (">");
	return (NULL);
}

static bool	is_redirection(const char *str)
{
	size_t		i;
	size_t		symbol_len;
	const char	*redir_symbol;

	i = 0;
	while (get_redir_symbol(i))
	{
		redir_symbol = get_redir_symbol(i);
		symbol_len = ft_strlen(get_redir_symbol(i));
		if (strncmp(str, redir_symbol, symbol_len) == 0)
			return (true);
		i++;
	}
	return (false);
}

bool	is_blank(char c)
{
	return (c && ft_strchr(" \t\n", c));
}

bool	is_metacharacter(char c)
{
	return (c && (is_blank(c) || ft_strchr("|&;()<>", c)));
}

static bool	is_word(const char *str)
{
	return (*str && !is_metacharacter(*str));
}

void	free_input(char **input)
{
	int	i;

	if (!input)
		return ;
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
	const char	*entry;
	char		*op;
	size_t		i;
	size_t		op_len;

	i = 0;
	while (i < NUM_OPERATORS)
	{
		entry = get_operator_at(i);
		op_len = ft_strlen(entry);
		if (strncmp(line, entry, op_len) == 0)
		{
			op = strndup(entry, op_len);
			if (!op)
				printf("strdup error\n");
			*rest = line + op_len;
			return (new_token(op, TK_OPERATOR, '\0'));
		}
		i++;
	}
	ft_purstr_fd("Unexpected Operator\n", STDERR_FILENO);
	return (NULL);
}

static t_Token	*redirection(char **rest, char *line)
{
	const char	*entry;
	char		*redir_symbol;
	size_t		i;
	size_t		symbol_len;

	i = 0;
	while (i < NUM_REDIR_SYMBOLS)
	{
		entry = get_redir_symbol(i);
		symbol_len = ft_strlen(entry);
		if (strncmp(line, get_redir_symbol(i), symbol_len) == 0)
		{
			redir_symbol = strdup(entry);
			if (!redir_symbol)
				printf("strdup error\n");
			*rest = line + symbol_len;
			return (new_token(redir_symbol, TK_REDIRECTION, '\0'));
		}
		i++;
	}
	ft_purstr_fd("Unexpected Operator\n", STDERR_FILENO);
	return (NULL);
}

char	*find_next_quote(char *line)
{
	char	quote_encountered;

	if (*line != SINGLE_QUOTE && *line != DOUBLE_QUOTE)
		return (NULL);
	else
	{
		quote_encountered = *line;
		line++;
		while (*line && *line != quote_encountered)
			line++;
		if (!*line)
		{
			ft_putstr_fd("Error: unclosed quote\n", STDERR_FILENO);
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

static t_Token	*next_token(char **line)
{
	if (is_operator(*line))
		return (operator(line, *line));
	if (is_redirection(*line))
		return (redirection(line, *line));
	if (is_word(*line))
		return (word(line, *line));
	return (NULL);
}

static bool	invalid_or_empty(t_Token *token, t_Token *head)
{
	if (!token)
		return (free_tokens(head), true);
	return (false);
}

static t_Token	*next_token(char **line)
{
	if (is_operator(*line))
		return (operator(line, *line));
	if (is_redirection(*line))
		return (redirection(line, *line));
	if (is_word(*line))
		return (word(line, *line));
	return (NULL);
}

static bool	invalid_or_empty(t_Token *token, t_Token *head)
{
	if (!token)
		return (free_tokens(head), true);
	return (false);
}

static void	link_token(t_Token **curr, t_Token *next)
{
	(*curr)->next = next;
	*curr = next;
}

t_Token	*tokenizer(char *line)
{
	t_Token	head;
	t_Token	*curr;
	t_Token	*next;

	head.next = NULL;
	curr = &head;
	while (*line)
	{
		while (*line && is_blank(*line))
			line++;
		next = next_token(&line);
		if (!next && head.next)
			line++;
		else if (!next)
			return (free_tokens(head.next), NULL);
		else
			link_token(&curr, next);
	}
	curr->next = new_token(NULL, TK_EOF, '\0');
	if (!is_valid_token_sequence(head.next,
			token_counter(head.next, TK_EOF)))
		return (free_tokens(head.next), NULL);
	return (head.next);
}

void	free_tokens(t_Token *token)
{
	t_Token	*next;

	while (token)
	{
		next = token->next;
		free(token->word);
		free(token);
		token = next;
	}
}
