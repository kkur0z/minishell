/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_remove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 01:05:07 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 21:31:02 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

static void	remove_env_variable(char *var_name, char ***env)
{
	int		j;
	char	*var;

	j = 0;
	while ((*env)[j])
	{
		var = (*env)[j];
		if (ft_strncmp(var, var_name, ft_strlen(var_name)) == 0
			&& (var[ft_strlen(var_name)] == '='
				|| var[ft_strlen(var_name)] == '\0'))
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
