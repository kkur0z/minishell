/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_add.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 01:09:16 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/17 01:14:01 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*clean_env_key(const char *key)
{
	char	*clean_key;
	char	*plus_pos;

	clean_key = ft_strdup(key);
	if (!clean_key)
		return (NULL);
	plus_pos = ft_strchr(clean_key, '+');
	if (plus_pos)
		*plus_pos = '\0';
	return (clean_key);
}

static int	update_existing_var(char **env, const char *key,
		const char *val_str, bool is_append)
{
	char	*old_value;
	char	*new_value;
	char	*full_entry;

	if (!val_str)
		return (1);
	old_value = env[0] + ft_strlen(key) + 1;
	if (ft_strncmp(env[0], key, ft_strlen(key)) != 0)
		return (0);
	if (is_append)
	{
		new_value = ft_strjoin(old_value, val_str);
		if (!new_value)
			return (0);
		full_entry = ms_join_key_value(key, new_value);
		free(new_value);
	}
	else
		full_entry = ms_join_key_value(key, val_str);
	if (!full_entry)
		return (0);
	free(env[0]);
	env[0] = full_entry;
	return (1);
}

static int	handle_var_update(char **env, const char *key, const char *val_str,
		bool is_append)
{
	if (!env || !env[0])
		return (0);
	return (update_existing_var(env, key, val_str, is_append));
}

static int	handle_new_var(const char *key, const char *val_str,
		t_shell_state *shell_state)
{
	char	**new_env;
	char	*full_entry;
	int		env_size;

	env_size = 0;
	while (shell_state->env[env_size])
		env_size++;
	if (!val_str || val_str[0] != '\0')
	{
		full_entry = ms_join_key_value(key, val_str);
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
	}
	return (1);
}

int	set_env_var(const char *key, const char *val_str,
		t_shell_state *shell_state, bool is_append)
{
	char	*clean_key;
	int		var_idx;
	int		result;

	clean_key = clean_env_key(key);
	if (!clean_key)
		return (0);
	var_idx = find_env_var_index(shell_state->env, clean_key,
			ft_strlen(clean_key));
	if (shell_state->env && shell_state->env[var_idx])
		result = handle_var_update(&shell_state->env[var_idx], clean_key,
				val_str, is_append);
	else
		result = handle_new_var(clean_key, val_str, shell_state);
	free(clean_key);
	return (result);
}
