/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 19:02:49 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:42:31 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	handle_parse_error(int parse_res_val, char *key, char *value,
		t_shell_state *shell_state)
{
	free(key);
	free(value);
	if (parse_res_val == 1)
		return (-1);
	shell_state->last_exit_status = 1;
	return (1);
}

int	try_handle_env_assignment(t_ASTNode *cmd, t_shell_state *shell_state)
{
	char	*key;
	char	*value;
	int		parse_res;

	if (!cmd || !cmd->args || !cmd->args[0] || cmd->args[1] != NULL)
		return (-1);
	parse_res = get_assignment_parts(cmd->args[0], &key, &value);
	if (parse_res != 0)
		return (handle_parse_error(parse_res, key, value, shell_state));
	if (set_env_var(key, value, shell_state, ENV_MODE_SET_ONLY))
	{
		shell_state->last_exit_status = 0;
		free(key);
		if (value)
			free(value);
		return (0);
	}
	else
	{
		shell_state->last_exit_status = 1;
		free(key);
		if (value)
			free(value);
		return (1);
	}
}

int	handle_dot_stat_failure(char *filename, t_shell_state *shell_state)
{
	ft_putstr_fd("bash: .: ", STDERR_FILENO);
	ft_putstr_fd(filename, STDERR_FILENO);

	if (errno == ENOENT)
		ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
	else if (errno == EACCES)
		ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
	else
	{
		ft_putstr_fd(": ", STDERR_FILENO);
		ft_putstr_fd(strerror(errno), STDERR_FILENO);
		ft_putchar_fd('\n', STDERR_FILENO);
	}
	shell_state->last_exit_status = 1;
	return (0);
}
