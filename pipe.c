/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 21:39:14 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/11 13:04:08 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	execute_pipe(t_ASTNode *ast, char **env)
{
	pid_t		*pid;
	int			**pipefd;
	int			i;
	int			len;
	int			j;
	t_ASTNode	*current;

	current = ast;
	len = 2;
	pid = malloc(sizeof(pid_t) * len);
	if (!pid)
		return (1);
	pipefd = malloc(sizeof(int *) * (len - 1));
	i = 0;
	while (i < len - 1)
	{
		pipefd[i] = malloc(sizeof(int) * 2);
		if (pipe(pipefd[i]) == -1)
			return (1);
		i++;
	}
	current = ast;
	i = 0;
	while (i < len)
	{
		pid[i] = fork();
		if (pid[i] == 0)
		{
			if (i > 0)
				dup2(pipefd[i - 1][0], STDIN_FILENO);
			if (i < len - 1)
				dup2(pipefd[i][1], STDOUT_FILENO);
			j = 0;
			while (j < len - 1)
			{
				close(pipefd[j][0]);
				close(pipefd[j][1]);
				j++;
			}
			if (i == 0)
				execute_ast(current->left, &env);
			else
				execute_ast(current->right, &env);
			exit(0);
		}
		else if (pid[i] < 0)
		{
			perror("fork failed");
			exit(1);
		}
		i++;
	}
	i = 0;
	while (i < len - 1)
	{
		close(pipefd[i][0]);
		close(pipefd[i][1]);
		i++;
	}
	i = 0;
	while (i < len)
	{
		waitpid(pid[i], NULL, 0);
		i++;
	}
	i = 0;
	while (i < len - 1)
	{
		free(pipefd[i]);
		i++;
	}
	free(pipefd);
	free(pid);
	return (0);
}
