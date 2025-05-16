/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_operator.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 20:16:16 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/16 20:24:41 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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
		if (ft_strncmp(str, op, op_len) == 0)
			return (true);
		i++;
	}
	return (false);
}

t_Token	*operator(char **rest, char *line)
{
	const char	*entry;
	char		*op;
	size_t		i;
	size_t		op_len;

	i = 0;
	while (i < NUM_OPERATORS)
	{
		entry = get_operator(i);
		op_len = ft_strlen(entry);
		if (ft_strncmp(line, entry, op_len) == 0)
		{
			op = ft_strndup(entry, op_len);
			if (!op)
				printf("strdup error\n");
			*rest = line + op_len;
			return (new_token(op, TK_OPERATOR, '\0'));
		}
		i++;
	}
	ft_putstr_fd("Unexpected Operator\n", STDERR_FILENO);
	return (NULL);
}
