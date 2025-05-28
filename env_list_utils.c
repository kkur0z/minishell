/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_list_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 00:00:00 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/28 11:28:33 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_exported_vars(t_env_var *env_list)
{
	int			count;
	t_env_var	*current;

	count = 0;
	current = env_list;
	while (current)
	{
		if (current->exported)
			count++;
		current = current->next;
	}
	return (count);
}

static char	*format_env_string(t_env_var *env_node)
{
	char	*env_str;
	size_t	key_len;
	size_t	val_len;

	key_len = ft_strlen(env_node->key);
	if (env_node->value)
	{
		val_len = ft_strlen(env_node->value);
		env_str = (char *)malloc(key_len + 1 + val_len + 1);
		if (!env_str)
			return (NULL);
		ft_strncpy(env_str, env_node->key, key_len);
		env_str[key_len] = '=';
		ft_strncpy(env_str + key_len + 1, env_node->value, val_len);
		env_str[key_len + 1 + val_len] = '\0';
	}
	else
	{
		env_str = ft_strdup(env_node->key);
	}
	return (env_str);
}

static char	**free_array_on_error(char **array, int upto_index)
{
	while (--upto_index >= 0)
		free(array[upto_index]);
	free(array);
	return (NULL);
}

char	**convert_env_list_to_array(t_env_var *env_list)
{
	t_env_var	*current;
	char		**env_array;
	int			count;
	int			i;

	count = count_exported_vars(env_list);
	env_array = (char **)malloc(sizeof(char *) * (count + 1));
	if (!env_array)
		return (NULL);
	current = env_list;
	i = 0;
	while (current && i < count)
	{
		if (current->exported)
		{
			env_array[i] = format_env_string(current);
			if (!env_array[i])
				return (free_array_on_error(env_array, i));
			i++;
		}
		current = current->next;
	}
	env_array[i] = NULL;
	return (env_array);
}

void	print_env(t_shell_state *shell_state)
{
	t_env_var	*current;

	if (!shell_state || !shell_state->env_list)
		return ;
	current = shell_state->env_list;
	while (current != NULL)
	{
		if (current->exported && current->value)
		{
			printf("%s=%s\n", current->key, current->value);
		}
		current = current->next;
	}
}
