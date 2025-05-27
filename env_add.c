/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_add.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 01:09:16 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 21:32:49 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*prepare_appended_value_entry(const char *current_env_str,
		const char *key, const char *val_str)
{
	char	*equal_pos_in_current;
	char	*temp_value_str;
	char	*old_value_content;
	char	*full_entry;

	if (val_str == NULL)
		return (NULL);
	equal_pos_in_current = ft_strchr(current_env_str, '=');
	if (equal_pos_in_current)
	{
		old_value_content = equal_pos_in_current + 1;
		temp_value_str = ft_strjoin(old_value_content, val_str);
	}
	else
	{
		temp_value_str = ft_strdup(val_str);
	}
	if (!temp_value_str)
		return (NULL);
	full_entry = ms_join_key_value(key, temp_value_str);
	free(temp_value_str);
	return (full_entry);
}

char	*prepare_set_value_entry(const char *key, const char *val_str)
{
	char	*full_entry;

	if (val_str == NULL)
		full_entry = ft_strdup(key);
	else
		full_entry = ms_join_key_value(key, val_str);
	return (full_entry);
}

static int	get_env_size(char **env)
{
	int	size;

	size = 0;
	if (env)
	{
		while (env[size])
			size++;
	}
	return (size);
}

static char	*create_full_entry_for_new_var(const char *key, const char *val_str)
{
	char	*full_entry;

	if (val_str == NULL)
	{
		full_entry = ft_strdup(key);
	}
	else
	{
		full_entry = ms_join_key_value(key, val_str);
	}
	return (full_entry);
}

int	handle_new_var(const char *key, const char *val_str,
		t_shell_state *shell_state)
{
	char	**new_env;
	char	*full_entry;
	int		env_size;

	env_size = get_env_size(shell_state->env);
	full_entry = create_full_entry_for_new_var(key, val_str);
	if (!full_entry)
		return (0);
	new_env = realloc_env(shell_state->env, env_size + 1);
	if (!new_env)
	{
		free(full_entry);
		return (0);
	}
	new_env[env_size] = full_entry;
	new_env[env_size + 1] = NULL;
	shell_state->env = new_env;
	return (1);
}
