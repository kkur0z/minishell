/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 10:48:59 by lchuang           #+#    #+#             */
/*   Updated: 2025/01/15 10:49:23 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cd_command(char **args)
{
	const char	*dir;

	if (!args[1])
	{
		dir = getenv("HOME");
		if (!dir)
		{
			fprintf(stderr, "minishell: cd: HOME not set\n");
			return ;
		}
	}
	else
	{
		dir = args[1];
	}
	if (chdir(dir) != 0)
	{
		perror("minishell:cd");
	}
}

int	execute_command(char **args)
{
	pid_t	pid;
	int		status;

	if (!args[0])
		return (0);
	pid = fork();
	if (pid == 0)
	{
		if (execvp(args[0], args) == -1)
		{
			perror("minishell");
			exit(EXIT_FAILURE);
		}
	}
	else if (pid < 0)
	{
		perror("minishell");
	}
	else
	{
		waitpid(pid, &status, 0);
	}
	return (0);
}
