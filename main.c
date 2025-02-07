/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/02/07 22:42:40 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_split(char **array_string)
{
	int	i;

	if (!array_string)
		return ;
	i = 0;
	while (array_string[i])
	{
		free(array_string[i]);
		i++;
	}
	free(array_string);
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

int	unset_command(char **args, char ***env)
{
	int		i;
	int		j;
	char	*var;

	if (!args[1])
	{
		printf("unset: not enough arguments\n");
		return (0);
	}
	i = 1;
	while (args[i])
	{
		if (!is_valid_identifier(args[i]))
		{
			printf("unset: `%s`: not a valid identifier\n", args[i]);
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
				printf("??");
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
	return (1);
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
		new_env[i] = env[i];
		i++;
	}
	new_env[i] = NULL;
	free(env);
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
	return (1);
}

void	print_env(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		printf("%s\n", env[i]);
		i++;
	}
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	char	**args;
	char	*key;
	char	*value;
	char	**env;

	(void)argv;
	(void)argc;
	env = duplicate_env(envp);
	while (1)
	{
		input = readline("minishell>");
		if (!input)
		{
			printf("exit\n");
			break ;
		}
		if (*input)
		{
			add_history(input);
			args = split_input(input);
			if (args && args[0])
			{
				if (ft_strncmp(args[0], "unset", 5) == 0)
				{
					unset_command(args, &env);
				}
				else if (ft_strncmp(args[0], "export", 6) == 0)
				{
					if (!args[1])
					{
						print_env(env);
					}
					else if (parse_export(args[1], &key, &value))
					{
						set_env_var(&env, key, args[1]);
						printf("Key: %s, Value: %s\n", key, value);
						free(key);
						free(value);
					}
					else
						printf("Invalid export format\n");
				}
				else if (ft_strncmp(args[0], "exit", 4) == 0)
				{
					free_split(args);
					break ;
				}
				else if (ft_strncmp(args[0], "cd", 2) == 0)
				{
					cd_command(args);
				}
				else
				{
					execute_command(args);
				}
			}
			free_split(args);
		}
		printf("\nyou entered:%s\n", input);
		free(input);
	}
	return (0);
}
