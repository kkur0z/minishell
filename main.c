/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/01/27 18:06:55 by lchuang          ###   ########.fr       */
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

int	ft_strncmp(const char *s1, const char *s2, int n)
{
	int	i;

	if (n <= 0)
		return (0);
	i = 0;
	while (i < n - 1 && s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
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

char	*ft_strncpy(char *dst, const char *src, size_t len)
{
	size_t	i;

	i = 0;
	while (src[i] && i < len)
	{
		dst[i] = src[i];
		i++;
	}
	while (i < len)
	{
		dst[i] = '\0';
		i++;
	}
	return (dst);
}

int	ft_strlen(const char *input)
{
	int	i;

	i = 0;
	while (input[i])
		i++;
	return (i);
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
			continue ;
		}
		j = 0;
		while ((*env)[j])
		{
			var = (*env)[j];
			if (ft_strncmp(var, args[i], ft_strlen(args[i]))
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
	return (1);
}

char	**duplicate_env(char **envp)
{
	char	**new_env;
	int		len;

	len = 0;
	while (envp[len])
		len++;
	new_env = malloc(sizeof(char *) * (len + 1));
	if (!new_env)
		return (NULL);

	int i = 0;
	while(i<len)
	{
		
		
		i++;
	}
	return (new_env);
}

int	set_env_var(char ***env, const char *key, const char *value)
{
	(void)env;
	(void)key;
	(void)value;
	return (1);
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
					if (parse_export(args[1], &key, &value))
					{
						set_env_var(&env, key, value);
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
