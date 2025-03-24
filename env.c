/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 15:08:07 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/24 16:04:37 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*expand_variable(char *input)
{
	char	*expanded;
	char	*env_var;

	expanded = NULL;
	if (input[0] == '$')
	{
		env_var = getenv(input + 1);
		if (env_var)
			expanded = ft_strdup(env_var);
		else
			expanded = ft_strdup("");
	}
	else
		expanded = ft_strdup(input);
	return (expanded);
}

void	print_env(char **env)
{
	int	i;

	if (!env)
		return ;
	i = 0;
	while (env[i])
	{
		printf("%s\n", env[i]);
		i++;
	}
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

char	**realloc_env(char **env, int new_size)
{
	char	**new_env;
	int		i;

	new_env = malloc((sizeof(char *) * (new_size + 1)));
	if (!new_env)
		return (NULL);
	i = 0;
	while (env[i] && i < new_size)
	{
		new_env[i] = ft_strdup(env[i]);
		i++;
	}
	new_env[i] = NULL;
	i = 0;
	while (env[i])
	{
		free(env[i]);
		i++;
	}
	free(env);
	return (new_env);
}

char	**duplicate_env(char **envp)
{
	char	**new_env;
	int		len;
	int		i;

	len = 0;
	while (envp[len])
		len++;
	new_env = malloc(sizeof(char *) * (len + 1));
	if (!new_env)
		return (NULL);
	i = 0;
	while (i < len)
	{
		new_env[i] = ft_strdup(envp[i]);
		if (!new_env[i])
		{
			while (i-- && i > 0)
				free(new_env[i]);
			free(new_env);
			return (NULL);
		}
		i++;
	}
	new_env[i] = NULL;
	return (new_env);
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

int	unset_command(char **args, char ***env)
{
	int		i;
	int		j;
	char	*var;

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
			i++;
			continue ;
		}
		j = 0;
		while ((*env)[j])
		{
			var = (*env)[j];
			if (ft_strncmp(var, args[i], ft_strlen(args[i])) == 0
				&& var[ft_strlen(args[i])] == '=')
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
		i++;
	}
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
