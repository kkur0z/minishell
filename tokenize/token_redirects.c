/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_redirects.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 20:17:13 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/16 20:32:39 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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
		if (ft_strncmp(str, redir_symbol, symbol_len) == 0)
			return (true);
		i++;
	}
	return (false);
}

t_Token	*redirection(char **rest, char *line)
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
		if (ft_strncmp(line, get_redir_symbol(i), symbol_len) == 0)
		{
			redir_symbol = strdup(entry);
			if (!redir_symbol)
				printf("strdup error\n");
			*rest = line + symbol_len;
			return (new_token(redir_symbol, TK_REDIRECTION, '\0'));
		}
		i++;
	}
	ft_putstr_fd("Unexpected Operator\n", STDERR_FILENO);
	return (NULL);
}
