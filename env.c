/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 15:08:07 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/24 16:51:16 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	parse_export(const char *input, char **key, char **value)
{
	int	i;

	i = 0;
	while (input[i] && input[i] != '=')
		i++;
	if (input[i] != '=' || i == 0)
		return (0);
	*key = malloc(sizeof(char) * (i + 1));
	if (!*key)
		return (0);
	ft_strncpy(*key, input, i);
	(*key)[i] = '\0';
	if (!is_valid_identifier(*key))
	{
		return (free(*key), 0);
	}
	*value = malloc(sizeof(char) * (ft_strlen(input) - i));
	if (!*value)
	{
		return (free(*key), 0);
	}
	ft_strncpy(*value, &input[i + 1], (ft_strlen(input) - i - 1));
	(*value)[ft_strlen(input) - i - 1] = '\0';
	return (1);
}

int	set_env_var(char ***env, const char *key, const char *value)
{
	int		key_len;
	int		i;
	char	**new_env;

	key_len = ft_strlen(key);
	i = 0;
	while ((*env)[i])
	{
		if (ft_strncmp((*env)[i], key, key_len) == 0
			&& (*env)[i][key_len] == '=')
		{
			free((*env)[i]);
			(*env)[i] = ft_strdup(value);
			return (1);
		}
		i++;
	}
	new_env = realloc_env(*env, i + 1);
	if (!new_env)
		return (0);
	new_env[i] = ft_strdup(value);
	new_env[i + 1] = NULL;
	*env = new_env;
	g_last_exit_status = 0;
	return (1);
}

int	export_command(char **args, char ***env)
{
	char	*key;
	char	*value;

	if (!args[1])
	{
		print_env(*env);
		g_last_exit_status = 0;
	}
	else if (parse_export(args[1], &key, &value))
	{
		set_env_var(env, key, args[1]);
		free(key);
		free(value);
		g_last_exit_status = 0;
	}
	else
	{
		g_last_exit_status = 1;
		printf("Invalid export format\n");
		return (0);
	}
	return (1);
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

int	unset_command(char **args, char ***env)
{
	int	i;

	if (!args[1])
	{
		printf("unset: not enough arguments\n");
		g_last_exit_status = 1;
		return (0);
	}
	i = 1;
	while (args[i])
	{
		if (!is_valid_identifier(args[i]))
		{
			printf("unset: `%s`: not a valid identifier\n", args[i]);
			g_last_exit_status = 1;
		}
		else
			remove_env_variable(args[i], env);
		i++;
	}
	g_last_exit_status = 0;
	return (1);
}
