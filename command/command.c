/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 10:48:59 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:33:15 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include <sys/stat.h>

static int	handle_dot_open_read_checks(char *filename, int fd,
		t_shell_state *shell_state)
{
	char	buffer;
	ssize_t	bytes_read;

	bytes_read = read(fd, &buffer, 1);
	if (bytes_read == -1)
	{
		ft_putstr_fd("bash: .: ", STDERR_FILENO);
		ft_putstr_fd(filename, STDERR_FILENO);
		if (errno == EISDIR)
			ft_putstr_fd(": is a directory\n", STDERR_FILENO);
		else
			ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
		shell_state->last_exit_status = 1;
		close(fd);
		return (0);
	}
	close(fd);
	shell_state->last_exit_status = 0;
	return (0);
}

static int	handle_dot_command(char **args, t_shell_state *shell_state)
{
	struct stat	st;
	int			fd;

	if (args[1] == NULL)
	{
		ft_putstr_fd("bash: .: filename argument required\n", STDERR_FILENO);
		shell_state->last_exit_status = 2;
		return (0);
	}
	if (stat(args[1], &st) == -1)
		return (handle_dot_stat_failure(args[1], shell_state));
	fd = open(args[1], O_RDONLY);
	if (fd == -1)
	{
		ft_putstr_fd("bash: .: ", STDERR_FILENO);
		ft_putstr_fd(args[1], STDERR_FILENO);
		ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
		shell_state->last_exit_status = 1;
		return (0);
	}
	return (handle_dot_open_read_checks(args[1], fd, shell_state));
}

static char	**prepare_command_args(t_ASTNode *cmd)
{
	char	**args;
	int		i;

	args = cmd->args;
	if (!args || !args[0])
		return (NULL);
	if (args[0][0] == '\0')
	{
		if (!args[1])
			return (NULL);
		i = 0;
		free(args[0]);
		while (args[i + 1])
		{
			args[i] = args[i + 1];
			i++;
		}
		args[i] = NULL;
		if (!args[0] || args[0][0] == '\0')
			return (NULL);
	}
	return (args);
}

static int	execute_builtin_or_external(char **args, t_shell_state *shell_state)
{
	int	node_res;

	node_res = 0;
	if (ft_strcmp(args[0], ".") == 0)
		return (handle_dot_command(args, shell_state));
	if (ft_strncmp(args[0], "exit", 5) == 0)
		node_res = exit_command(args, shell_state);
	else if (ft_strncmp(args[0], "unset", 6) == 0)
		unset_command(args, shell_state);
	else if (ft_strncmp(args[0], "export", 7) == 0)
		export_command(args, shell_state);
	else if (ft_strncmp(args[0], "env", 4) == 0)
		env_command(args, shell_state);
	else if (ft_strncmp(args[0], "cd", 3) == 0)
		cd_command(args, shell_state);
	else if (ft_strncmp(args[0], "echo", 5) == 0)
		echo_command(args, shell_state);
	else if (ft_strncmp(args[0], "pwd", 4) == 0)
		pwd_command(shell_state);
	else if (ft_strncmp(args[0], "expr", 5) == 0)
		expr_command(args, shell_state);
	else
		execute_command(args, shell_state);
	return (node_res);
}

int	node_command(t_ASTNode *cmd, t_shell_state *shell_state)
{
	char	**args;
	int		node_res;
	int		assignment_handler_res;

	args = prepare_command_args(cmd);
	if (!args)
		return (0);
	assignment_handler_res = try_handle_env_assignment(cmd, shell_state);
	if (assignment_handler_res >= 0)
		node_res = assignment_handler_res;
	else
	{
		if (args[0] == NULL)
			node_res = 0;
		else
			node_res = execute_builtin_or_external(args, shell_state);
	}
	if (node_res != -1)
		reset_redirects(cmd, shell_state);
	return (node_res);
}
