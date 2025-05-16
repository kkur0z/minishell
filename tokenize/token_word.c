/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_word.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 20:23:41 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/16 20:26:49 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	is_blank(char c)
{
	return (c && ft_strchr(" \t\n", c));
}

static bool	is_metacharacter(char c)
{
	return (c && (is_blank(c) || ft_strchr("|&;()<>", c)));
}

static bool	is_word(const char *str)
{
	return (*str && !is_metacharacter(*str));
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

t_Token	*word(char **rest, char *line)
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
	word = ft_strndup(start, end - start);
	if (!word)
		printf("strndup error\n");
	*rest = end;
	return (new_token(word, TK_WORD, '\0'));
}
