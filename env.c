/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 15:08:07 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/16 20:24:33 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_env(char **env)
{
	int	i;

	i = 0;
	if (!env)
		return ;
	while (env[i])
		free(env[i++]);
	free(env);
}

static char	*ms_join_key_value(const char *key, const char *value_str)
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

int	find_env_var_index(char **env_list, const char *key, int key_len)
{
	int	i;

	i = 0;
	while (env_list && env_list[i])
	{
		if (ft_strncmp(env_list[i], key, key_len) == 0
			&& (env_list[i][key_len] == '=' || env_list[i][key_len] == '\0'))
		{
			return (i);
		}
		i++;
	}
	return (i);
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

void	remove_env_variable(char *var_name, char ***env)
{
	int		j;
	char	*var;

	j = 0;
	while ((*env)[j])
	{
		var = (*env)[j];
		if (ft_strncmp(var, var_name, ft_strlen(var_name)) == 0
			&& var[ft_strlen(var_name)] == '=')
		{
			free(var);
			while ((*env)[j + 1])
			{
				(*env)[j] = (*env)[j + 1];
				j++;
			}
			(*env)[j] = NULL;
			break ;
		}
		j++;
	}
}

void	unset_command(char **args, t_shell_state *shell_state)
{
	int	i;

	if (!args[1])
	{
		printf("unset: not enough arguments\n");
		shell_state->last_exit_status = 1;
	}
	i = 1;
	while (args[i])
	{
		if (!is_valid_identifier(args[i]))
		{
			printf("unset: `%s`: not a valid identifier\n", args[i]);
			shell_state->last_exit_status = 1;
		}
		else
			remove_env_variable(args[i], &shell_state->env);
		i++;
	}
	shell_state->last_exit_status = 0;
}
