/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 16:22:28 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/16 19:08:09 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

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
	char		*full_path;
	extern char	**environ;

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

static void	handle_parent_process(pid_t pid, t_shell_state *shell_state)
{
	int					status;
	struct sigaction	old_int;
	struct sigaction	old_quit;

	set_parent_ignore(&old_int, &old_quit);
	waitpid(pid, &status, 0);
	restore_sig_handlers(&old_int, &old_quit);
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

void	execute_command(char **args, t_shell_state *shell_state)
{
	pid_t	pid;

	if (!args[0])
		return ;
	pid = fork();
	if (pid == 0)
	{
		set_child_signals();
		execute_child_process(args, shell_state);
	}
	else if (pid < 0)
		perror("minishell");
	else
		handle_parent_process(pid, shell_state);
}
