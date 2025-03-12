/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 10:48:59 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/12 16:42:02 by lchuang          ###   ########.fr       */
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
			perror("minishell: cd: HOME not set");
			last_exit_status = 1;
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
		last_exit_status = 1;
	}
	else
		last_exit_status = 0;
}

char	*join_path(const char *dir, const char *cmd)
{
	char	*full_path;
	int		len;
	int		i;
	int		j;

	len = ft_strlen(dir) + ft_strlen(cmd) + 2;
	full_path = malloc(sizeof(char) * len);
	if (!full_path)
		return (NULL);
	i = 0;
	while (dir[i])
	{
		full_path[i] = dir[i];
		i++;
	}
	full_path[i++] = '/';
	j = 0;
	while (cmd[j])
	{
		full_path[i + j] = cmd[j];
		j++;
	}
	full_path[i + j] = '\0';
	return (full_path);
}

char	*find_command_path(const char *cmd)
{
	char	*path_env;
	char	**paths;
	int		i;
	char	*full_path;

	if (!cmd || !*cmd)
		return (NULL);
	if (access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	path_env = getenv("PATH");
	if (!path_env)
		return (NULL);
	paths = split_input(path_env, ':');
	if (!paths)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		full_path = join_path(paths[i], cmd);
		if (!full_path)
			break ;
		if (access(full_path, X_OK) == 0)
		{
			free_split(paths);
			return (full_path);
		}
		free(full_path);
		i++;
	}
	free_split(paths);
	return (NULL);
}

int	execute_command(char **args)
{
	pid_t		pid;
	int			status;
	char		*full_path;
	extern char	**environ;

	if (!args[0])
		return (0);
	pid = fork();
	if (pid == 0)
	{
		full_path = find_command_path(args[0]);
		if (!full_path)
		{
			perror("minishell: command not found");
			exit(EXIT_FAILURE);
		}
		if (execve(full_path, args, environ) == -1)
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
		if (WIFEXITED(status))
		{
			last_exit_status = WEXITSTATUS(status);
		}
		else if (WIFSIGNALED(status))
		{
			last_exit_status = 128 + WTERMSIG(status);
		}
	}
	return (0);
}
