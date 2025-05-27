/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 15:08:07 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 21:27:58 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ms_join_key_value(const char *key, const char *value_str)
{
	size_t	key_len;
	size_t	value_len;
	char	*result;

	key_len = ft_strlen(key);
	if (value_str)
	{
		value_len = ft_strlen(value_str);
		result = (char *)malloc(key_len + 1 + value_len + 1);
		if (!result)
			return (NULL);
		ft_strncpy(result, key, key_len);
		result[key_len] = '=';
		ft_strncpy(result + key_len + 1, value_str, value_len);
		result[key_len + 1 + value_len] = '\0';
	}
	else
	{
		result = (char *)malloc(key_len + 1);
		if (!result)
			return (NULL);
		ft_strncpy(result, key, key_len);
		result[key_len] = '\0';
	}
	return (result);
}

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
	{
		if (!shell_state->env[var_idx])
			result = 0;
		else
			result = update_existing_var(&shell_state->env[var_idx], clean_key,
					val_str, is_append);
	}
	else
		result = handle_new_var(clean_key, val_str, shell_state);
	free(clean_key);
	return (result);
}

static void	handle_single_export(char *arg, t_shell_state *shell_state)
{
	char	*key;
	char	*value;
	bool	is_append;

	if (parse_export(arg, &key, &value, &is_append))
	{
		set_env_var(key, value, shell_state, is_append);
		free(key);
		if (value)
			free(value);
		shell_state->last_exit_status = 0;
	}
	else
	{
		shell_state->last_exit_status = 1;
		ft_putstr_fd("minishell: export: `", STDERR_FILENO);
		ft_putstr_fd(arg, STDERR_FILENO);
		ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
	}
}

void	export_command(char **args, t_shell_state *shell_state)
{
	int	i;

	if (!args[1])
	{
		print_env(shell_state->env);
		shell_state->last_exit_status = 0;
		return ;
	}
	i = 1;
	while (args[i])
	{
		handle_single_export(args[i], shell_state);
		i++;
	}
}
