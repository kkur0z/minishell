/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 21:39:14 by lchuang           #+#    #+#             */
/*   Updated: 2025/04/04 17:21:26 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	**setup_pipes(int len)
{
	int	**pipefd;
	int	i;

	pipefd = malloc(sizeof(int *) * (len - 1));
	i = 0;
	while (i < len - 1)
	{
		pipefd[i] = malloc(sizeof(int) * 2);
		if (pipe(pipefd[i]) == -1)
		{
			perror("pipe failed");
			return (NULL);
		}
		i++;
	}
	return (pipefd);
}

void	fork_and_execute(int i, int **pipefd, t_ASTNode *ast, char **env)
{
	int	j;
	int	len;
	int	result;

	len = 2;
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
		result = execute_ast(ast->left, &env);
	else
		result = execute_ast(ast->right, &env);
	if (result == 1)
		exit(1);
	exit(0);
}

int	close_pipe(int **pipefd, pid_t *pid)
{
	int	status;
	int	exit_flag;

	exit_flag = 0;
	close(pipefd[0][0]);
	close(pipefd[0][1]);
	waitpid(pid[0], &status, 0);
	if (WIFEXITED(status) && WEXITSTATUS(status) == 1)
		exit_flag = 1;
	waitpid(pid[1], &status, 0);
	if (WIFEXITED(status) && WEXITSTATUS(status) == 1)
		exit_flag = 1;
	free(pipefd[0]);
	free(pipefd[1]);
	return (exit_flag);
}

void	run_pipe(pid_t *pid, int **pipefd, t_ASTNode *ast, char **env)
{
	int	i;
	int	len;

	len = 2;
	i = 0;
	while (i < len)
	{
		pid[i] = fork();
		if (pid[i] == 0)
			fork_and_execute(i, pipefd, ast, env);
		else if (pid[i] < 0)
		{
			perror("fork failed");
			exit(1);
		}
		i++;
	}
}

int	execute_pipe(t_ASTNode *ast, char **env)
{
	pid_t	*pid;
	int		**pipefd;
	int		exit_flag;

	exit_flag = 0;
	pid = malloc(sizeof(pid_t) * 2);
	if (!pid)
		return (1);
	pipefd = setup_pipes(2);
	if (!pipefd)
	{
		free(pid);
		return (1);
	}
	run_pipe(pid, pipefd, ast, env);
	exit_flag = close_pipe(pipefd, pid);
	free(pipefd);
	free(pid);
	return (exit_flag);
}
