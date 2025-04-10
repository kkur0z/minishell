/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 10:48:59 by lchuang           #+#    #+#             */
/*   Updated: 2025/04/10 19:10:21 by lchuang          ###   ########.fr       */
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

void	cd_command(char **args, t_shell_state *shell_state)
{
	const char	*dir;

	if (!args[1])
	{
		dir = getenv("HOME");
		if (!dir)
		{
			perror("minishell: cd: HOME not set");
			shell_state->last_exit_status = 1;
			return ;
		}
	}
	else
		dir = args[1];
	if (chdir(dir) != 0)
	{
		perror("minishell:cd");
		shell_state->last_exit_status = 1;
		return ;
	}
	else
		shell_state->last_exit_status = 0;
}

void	echo_command(char **args, t_shell_state *shell_state)
{
	int	i;
	int	no_newline;

	i = 1;
	no_newline = 0;
	if (args[i] != NULL && ft_strncmp(args[i], "-n", 2) == 0)
	{
		no_newline = 1;
		i++;
	}
	while (args[i] != NULL)
	{
		if (ft_strncmp(args[i], "$?", 2) == 0)
			printf("%d", shell_state->last_exit_status);
		else
			printf("%s", expand_variable(args[i]));
		if (args[i + 1] != NULL)
			printf(" ");
		i++;
	}
	if (!no_newline)
		printf("\n");
}

int	node_command(t_ASTNode *cmd, char ***env, t_shell_state *shell_state)
{
	char	**args;

	args = cmd->args;
	if (ft_strncmp(args[0], "exit", 5) == 0)
		return (1);
	else if (ft_strncmp(args[0], "unset", 5) == 0)
		unset_command(args, env, shell_state);
	else if (ft_strncmp(args[0], "export", 6) == 0)
		export_command(args, env, shell_state);
	else if (ft_strncmp(args[0], "cd", 2) == 0)
		cd_command(args, shell_state);
	else if (ft_strncmp(args[0], "echo", 4) == 0)
		echo_command(args, shell_state);
	else
		execute_command(args, shell_state);
	reset_redirects(cmd);
	return (0);
}
