/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/05 16:10:51 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 21:12:22 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_pipes(int **pipefd, int upto)
{
	while (--upto >= 0)
		free(pipefd[upto]);
	free(pipefd);
}

static int	extract_key(const char *input, char **key, bool *is_append)
{
	int	i;

	i = 0;
	while (input[i] && input[i] != '=')
		i++;
	if (i == 0)
		return (0);
	if (i > 0 && input[i - 1] == '+')
	{
		*is_append = true;
		i--;
	}
	*key = malloc(sizeof(char) * (i + 1));
	if (!*key)
		return (0);
	ft_strncpy(*key, input, i);
	(*key)[i] = '\0';
	return (i);
}

static int	extract_value(const char *input, int key_len_from_extract_key,
		char **value, bool is_append)
{
	const char	*value_ptr;
	size_t		parsed_key_len;

	parsed_key_len = key_len_from_extract_key;
	if (is_append)
		parsed_key_len++;
	if (input[parsed_key_len] != '=')
	{
		*value = NULL;
		return (1);
	}
	value_ptr = input + parsed_key_len + 1;
	if (*value_ptr == '\\0')
	{
		*value = ft_strdup("");
		if (!*value)
			return (0);
		return (1);
	}
	*value = ft_strdup(value_ptr);
	if (!*value)
		return (0);
	return (1);
}

int	parse_export(const char *input, char **key, char **value, bool *is_append)
{
	int	key_len;

	*is_append = false;
	key_len = extract_key(input, key, is_append);
	if (!key_len || !is_valid_identifier(*key))
	{
		if (*key && key_len > 0)
			free(*key);
		return (0);
	}
	if (!extract_value(input, key_len, value, *is_append))
	{
		free(*key);
		return (0);
	}
	return (1);
}

int	get_assignment_parts(const char *arg, char **key, char **value)
{
	char	*eq_ptr;

	*key = NULL;
	*value = NULL;
	eq_ptr = ft_strchr(arg, '=');
	if (eq_ptr == NULL || eq_ptr == arg)
		return (1);
	*key = ft_substr(arg, 0, eq_ptr - arg);
	if (!(*key))
		return (2);
	*value = ft_strdup(eq_ptr + 1);
	if (!(*value))
	{
		free(*key);
		*key = NULL;
		return (2);
	}
	return (0);
}
