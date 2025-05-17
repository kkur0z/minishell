/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/05 16:10:51 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/17 15:34:21 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_strncpy(char *dst, const char *src, size_t len)
{
	size_t	i;

	i = 0;
	while (src[i] && i < len)
	{
		dst[i] = src[i];
		i++;
	}
	while (i < len)
	{
		dst[i] = '\0';
		i++;
	}
	return (dst);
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

static int	extract_value(const char *input, int key_len, char **value,
		bool is_append)
{
	int	value_len;

	if (input[key_len] != '=')
	{
		*value = NULL;
		return (1);
	}
	if (is_append)
		value_len = ft_strlen(input) - key_len - 2;
	else
		value_len = ft_strlen(input) - key_len - 1;
	*value = malloc(sizeof(char) * (value_len + 1));
	if (!*value)
		return (0);
	if (is_append)
		ft_strncpy(*value, &input[key_len + 2], value_len);
	else
		ft_strncpy(*value, &input[key_len + 1], value_len);
	(*value)[value_len] = '\0';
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
