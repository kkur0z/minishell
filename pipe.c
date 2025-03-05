/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipe.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 21:39:14 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/02 19:46:54 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "tokenize/tokenizer.h"

char	*append_to_command(char *command, const char *value)
{
	char	*new_command;
	size_t	new_len;

	new_len = 0;
	if (command)
		new_len += ft_strlen(command);
	new_len += ft_strlen(value);
	if (command && value[0] != '|')
		new_len++;
	new_command = malloc(sizeof(char) * (new_len + 1));
	if (!new_command)
	{
		perror("malloc failed");
		exit(1);
	}
	new_command[0] = '\0';
	if (command)
	{
		ft_strlcpy(new_command, command, new_len + 1);
		if (command && value[0] != '|')
			ft_strlcat(new_command, " ", new_len + 1);
		free(command);
	}
	ft_strlcat(new_command, value, new_len + 1);
	return (new_command);
}

void	parse_command(char *input, char **env)
{
	t_Token	*current;
	char	*command;
	int		exec_current;

	int last_status = 0;
	exec_current = 1;
	command = NULL;
	(void)env;
	current = tokenizer(input);
	while (current->kind != TK_EOF)
	{
		if (current->kind == TK_WORD)
		{
			command = append_to_command(command, current->word);
		}
		else if (ft_strncmp(current->word, "&&", 2) == 0
			|| ft_strncmp(current->word, "||", 2) == 0)
		{
			if (exec_current)
				last_status = pipe_command(command, env);
			if (ft_strncmp(current->word, "&&", 2) == 0 && last_status == 0)
				exec_current = 1;
			if (ft_strncmp(current->word, "||", 2) == 0 && last_status != 0)
				exec_current = 1;
			free(command);
			command = NULL;
		}
		current = current->next;
	}
	if (exec_current && command)
		last_status = pipe_command(command, env);
	free(command);
	command = NULL;
}
int	pipe_command(char *input, char **env)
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
	return (0);
}
