/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/24 16:22:28 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/28 11:49:36 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*find_command_path(const char *cmd, t_shell_state *shell_state)
{
	char		*path_env_value;
	t_env_var	*path_node;

	if (!cmd || !*cmd)
		return (NULL);
	if (ft_strchr(cmd, '/') && access(cmd, X_OK) == 0)
		return (ft_strdup(cmd));
	path_node = find_env_node(shell_state->env_list, "PATH");
	if (!path_node || !path_node->value || !path_node->exported)
		return (NULL);
	path_env_value = path_node->value;
	return (get_env_path(path_env_value, cmd));
}

static void	prepare_execution_data(char **args, t_shell_state *shell_state,
		char **full_path_out, char ***exec_envp_out)
{
	*full_path_out = find_command_path(args[0], shell_state);
	if (!(*full_path_out))
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(args[0], STDERR_FILENO);
		ft_putstr_fd(": command not found\n", STDERR_FILENO);
		exit(127);
	}
	*exec_envp_out = convert_env_list_to_array(shell_state->env_list);
	if (!(*exec_envp_out) && shell_state->env_list != NULL)
	{
		ft_putstr_fd("minishell: failed to ", STDERR_FILENO);
		ft_putstr_fd("prepare environment for command execution\n",
			STDERR_FILENO);
		free(*full_path_out);
		exit(125);
	}
}

void	execute_child_process(char **args, t_shell_state *shell_state)
{
	char	*full_path;
	char	**exec_envp;

	prepare_execution_data(args, shell_state, &full_path, &exec_envp);
	if (execve(full_path, args, exec_envp) == -1)
	{
		perror("minishell");
		free(full_path);
		free_split(exec_envp);
		if (errno == EACCES)
			exit(126);
		else if (errno == ENOENT)
			exit(127);
		else
			exit(126);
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
