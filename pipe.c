/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 18:24:20 by lchuang           #+#    #+#             */
/*   Updated: 2025/02/09 18:57:09 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	pipe_command(char *input, char **env)
{
	char **cmp;
	int pipefd[2];
	pid_t pid1;
	pid_t pid2;

	cmp = split_input(input, '|');
	printf("HERE cmp1:%s,cmp2:%s", cmp[0], cmp[1]);

	if (pipe(pipefd) == -1)
	{
		perror("pipe failed");
		exit(1);
	}
	pid1 = fork();
	if (pid1 == 0)
	{
		close(pipefd[0]);
		dup2(pipefd[1], STDOUT_FILENO);
		check_command(cmp[0], env);
		close(pipefd[1]);
		exit(0);
	}
	else if (pid1 < 0)
		perror("pid1");
	pid2 = fork();
	if (pid2 == 0)
	{
		close(pipefd[1]);
		dup2(pipefd[0], STDIN_FILENO);
		check_command(cmp[1], env);
		close(pipefd[0]);
		exit(0);
	}
	else if (pid2 < 0)
		perror("pid2");
	close(pipefd[0]);
	close(pipefd[1]);
	waitpid(pid1, NULL, 0);
	waitpid(pid2, NULL, 0);
}