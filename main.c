/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:20:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/02/09 15:34:25 by lchuang          ###   ########.fr       */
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

void	pipe_command(char *input) //(char *cmd1, char *cmd2)
{
	char	**cmp;

	cmp = split_input(input, '|');
	printf("HERE cmp1:%s,cmp2:%s", cmp[0], cmp[1]);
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
			args = split_input(input, ' ');
			if (args && args[0])
			{
				if (ft_strchr(input, '|') != 0)
				{
					pipe_command(input);
				}
				else if (ft_strncmp(args[0], "unset", 5) == 0)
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
