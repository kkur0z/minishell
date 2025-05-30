/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 15:08:07 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:22:15 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <stdio.h>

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

static void	handle_single_export(char *arg, t_shell_state *shell_state)
{
	char			*key;
	char			*value;
	bool			is_append;
	t_env_set_mode	mode;

	shell_state->last_exit_status = 1;
	if (parse_export(arg, &key, &value, &is_append))
	{
		if (is_append)
			mode = ENV_MODE_APPEND_EXPORT;
		else
			mode = ENV_MODE_EXPORT;
		if (set_env_var(key, value, shell_state, mode))
			shell_state->last_exit_status = 0;
		free(key);
		if (value)
			free(value);
	}
	else
	{
		ft_putstr_fd("minishell: export: `", STDERR_FILENO);
		ft_putstr_fd(arg, STDERR_FILENO);
		ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
	}
}

void	env_command(char **args, t_shell_state *shell_state)
{
	if (args[1])
	{
		ft_putstr_fd("env: too many arguments\n", STDERR_FILENO);
		shell_state->last_exit_status = 127;
		return ;
	}
	print_env(shell_state);
	shell_state->last_exit_status = 0;
}

void	export_command(char **args, t_shell_state *shell_state)
{
	int	i;

	if (!args[1])
	{
		print_export_format(shell_state);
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
