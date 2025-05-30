/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 16:48:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:22:13 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>

void	print_export_format(t_shell_state *shell_state)
{
	t_env_var	*current;

	if (!shell_state || !shell_state->env_list)
		return ;
	current = shell_state->env_list;
	while (current != NULL)
	{
		if (current->exported)
		{
			if (current->value)
				printf("declare -x %s=\"%s\"\n", current->key, current->value);
			else
				printf("declare -x %s\n", current->key);
		}
		current = current->next;
	}
}

char	*get_env_path(char *path_env, const char *cmd)
{
	int		i;
	char	*full_path;
	char	**paths;

	paths = ft_split(path_env, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		full_path = join_path(paths[i], cmd);
		if (!full_path)
			break ;
		if (access(full_path, X_OK) == 0)
		{
			free_split(paths);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	free_split(paths);
	return (NULL);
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

int	is_valid_identifier(const char *str)
{
	int	i;

	if (!str || str[0] == '\0')
		return (0);
	if (!((str[0] >= 'A' && str[0] <= 'Z') || (str[0] >= 'a' && str[0] <= 'z')
			|| (str[0] == '_')))
	{
		return (0);
	}
	i = 1;
	while (str[i])
	{
		if (!((str[i] >= 'A' && str[i] <= 'Z') || (str[i] >= 'a'
					&& str[i] <= 'z') || (str[i] >= '0' && str[i] <= '9')
				|| str[i] == '_'))
		{
			return (0);
		}
		i++;
	}
	return (1);
}

char	*get_replacement_value(const char *var_name, t_shell_state *shell_state)
{
	t_env_var	*env_node;

	env_node = find_env_node(shell_state->env_list, (char *)var_name);
	if (env_node)
	{
		if (env_node->value)
			return (env_node->value);
		else
			return ("");
	}
	return ("");
}
