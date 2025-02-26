/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 21:39:14 by lchuang           #+#    #+#             */
/*   Updated: 2025/02/26 23:22:40 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "tokenize/tokenizer.h"

void	parse_command(char *input, char **env)
{
	t_Token	*current;
	char *command;
	
	current = tokenizer(input);
	while (current->kind != TK_EOF)
	{
		if (current->kind == TK_WORD)
		{
			//append_to_command(command, current->value);
		}
		printf("here: %s ,", current->word);
		printf("type: %u \n", current->kind);
		current = current->next;
	}
}
void	pipe_command(char *input, char **env)
{
	char	**cmp;
	pid_t	*pid;
	int		**pipefd;
	int		i;
	int		len;
	int		j;

	cmp = split_input(input, '|');
	len = 0;
	while (cmp[len])
		len++;
	pid = malloc(sizeof(pid_t) * len);
	if (!pid)
		exit(1);
	pipefd = malloc(sizeof(int *) * (len - 1));
	i = 0;
	while (i < len - 1)
	{
		pipefd[i] = malloc(sizeof(int) * 2);
		if (pipe(pipefd[i]) == -1)
		{
			perror("pipe failed");
			exit(1);
		}
		i++;
	}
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
			check_command(cmp[i], env);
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
}
