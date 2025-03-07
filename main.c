/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/06 21:49:52 by lchuang          ###   ########.fr       */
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

void	check_command(char *input, char ***env)
{
	char	*key;
	char	*value;
	char	**args;

	args = split_input(input, ' ');
	if (args && args[0])
	{
		if (ft_strchr(input, '|') != 0 || ft_strchr(input, '&') != 0)
			parse_command(input, *env);
		else if (ft_strncmp(args[0], "unset", 5) == 0)
			unset_command(args, env);
		else if (ft_strncmp(args[0], "export", 6) == 0)
		{
			if (!args[1])
				print_env(*env);
			else if (parse_export(args[1], &key, &value))
			{
				set_env_var(env, key, args[1]);
				printf("Key: %s, Value: %s\n", key, value);
				free(key);
				free(value);
			}
			else
				printf("Invalid export format\n");
		}
		else if (ft_strncmp(args[0], "cd", 2) == 0)
			cd_command(args);
		else
			execute_command(args);
	}
	free_split(args);
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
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
			if (ft_strncmp(input, "exit", 4) == 0)
				break ;
			else
				check_command(input, &env);
		}
		printf("\nyou entered:%s\n", input);
		free(input);
	}
	return (0);
}
