/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 16:22:28 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/14 02:04:24 by kkurose          ###   ########.fr       */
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
	char				*full_path;
	extern char			**environ;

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
	pid_t				pid;
	int					status;
	struct sigaction	old_int;
	struct sigaction	old_quit;

	if (!args[0])
		return ;
	pid = fork();
	if (pid == 0)
	{
		// g_signal_status = EXECUTING;
		set_child_signals();
		execute_child_process(args, shell_state);
	}
	else if (pid < 0)
		perror("minishell");
	else
	{
		// g_signal_status = EXECUTING;
		set_parent_ignore(&old_int, &old_quit);
		waitpid(pid, &status, 0);
		restore_sig_handlers(&old_int, &old_quit);
		// g_signal_status = INTERACTIVE;
		if (WIFEXITED(status))
			shell_state->last_exit_status = WEXITSTATUS(status);
		else if (WIFSIGNALED(status))
		{
			if (WTERMSIG(status) == SIGINT)
				ft_putendl_fd("", STDOUT_FILENO);
			else if (WTERMSIG(status) == SIGQUIT)
				ft_putendl_fd("Quit (core dumped)", 1);
			shell_state->last_exit_status = 128 + WTERMSIG(status);
		}
		set_interactive_signals();
	}
}
