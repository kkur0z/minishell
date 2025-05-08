/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 16:22:28 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/08 18:39:33 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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

char	*get_env_path(char *path_env, const char *cmd)
{
	int		i;
	char	*full_path;
	char	**paths;

	paths = ft_split(path_env, ':');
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

char	*find_command_path(const char *cmd, t_shell_state *shell_state)
{
	char	*path_env;

	if (!cmd || !*cmd)
		return (NULL);
	if (access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	path_env = find_env_var_in_state(shell_state->env, "PATH");
	if (!path_env)
		return (NULL);
	return (get_env_path(path_env, cmd));
}

void	execute_child_process(char **args, t_shell_state *shell_state)
{
	struct sigaction	sa_dfl;
	char				*full_path;
	extern char			**environ;

	sigemptyset(&sa_dfl.sa_mask);
	sa_dfl.sa_handler = SIG_DFL;
	sa_dfl.sa_flags = 0;
	sigaction(SIGINT, &sa_dfl, NULL);
	sigaction(SIGQUIT, &sa_dfl, NULL);
	full_path = find_command_path(args[0], shell_state);
	if (!full_path)
	{
		perror("minishell: command not found");
		exit(127);
	}
	if (execve(full_path, args, environ) == -1)
	{
		perror("minishell");
		exit(127);
	}
}

void	execute_command(char **args, t_shell_state *shell_state)
{
	pid_t	pid;
	int		status;

	if (!args[0])
		return ;
	pid = fork();
	if (pid == 0)
	{
		g_signal_status = EXECUTING;
		execute_child_process(args, shell_state);
	}
	else if (pid < 0)
		perror("minishell");
	else
	{
		g_signal_status = EXECUTING;
		waitpid(pid, &status, 0);
		g_signal_status = INTERACTIVE;
		set_signal(0, NULL);
		if (WIFEXITED(status))
			shell_state->last_exit_status = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
			shell_state->last_exit_status = 128 + WTERMSIG(status);
	}
}
