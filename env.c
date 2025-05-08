/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 15:08:07 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/08 08:50:38 by lchuang          ###   ########.fr       */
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
		value_len = ft_strlen(value_str);
	else
		value_len = 0;
	result = (char *)malloc(key_len + 1 + value_len + 1);
	if (!result)
		return (NULL);
	ft_strncpy(result, key, key_len);
	result[key_len] = '=';
	if (value_str)
		ft_strncpy(result + key_len + 1, value_str, value_len);
	else
		result[key_len + 1] = '\0';
	return (result);
}

int	find_env_var_index(char **env_list, const char *key, int key_len)
{
	int	i;

	i = 0;
	while (env_list && env_list[i])
	{
		if (ft_strncmp(env_list[i], key, key_len) == 0
			&& env_list[i][key_len] == '=')
		{
			return (i);
		}
		i++;
	}
	return (i);
}

int	set_env_var(const char *key, const char *val_str,
		t_shell_state *shell_state)
{
	int		key_len;
	int		var_idx;
	char	**new_env;
	char	*full_entry;

	key_len = ft_strlen(key);
	full_entry = ms_join_key_value(key, val_str);
	if (!full_entry)
		return (0);
	var_idx = find_env_var_index(shell_state->env, key, key_len);
	if (shell_state->env && (shell_state->env)[var_idx] != NULL)
	{
		free((shell_state->env)[var_idx]);
		(shell_state->env)[var_idx] = full_entry;
		return (1);
	}
	else
	{
		new_env = realloc_env(shell_state->env, var_idx + 1);
		if (!new_env)
		{
			free(full_entry);
			return (0);
		}
		new_env[var_idx] = full_entry;
		new_env[var_idx + 1] = NULL;
		shell_state->env = new_env;
		return (1);
	}
}

void	export_command(char **args, t_shell_state *shell_state)
{
	char	*key;
	char	*value;
	int		i;

	i = 1;
	if (!args[1])
	{
		print_env(shell_state->env);
		shell_state->last_exit_status = 0;
	}
	while (args[i])
	{
		if (parse_export(args[i], &key, &value))
		{
			set_env_var(key, value, shell_state);
			free(key);
			free(value);
			shell_state->last_exit_status = 0;
		}
		else
		{
			shell_state->last_exit_status = 1;
			ft_putstr_fd("minishell: export: `", STDERR_FILENO);
			ft_putstr_fd(args[i], STDERR_FILENO);
			ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
		}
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
