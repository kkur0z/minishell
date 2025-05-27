/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/15 10:48:59 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 14:18:04 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	attempt_update_existing_env_var(char *key, char *value,
		t_shell_state *shell_state)
{
	int	key_len;
	int	var_idx;
	int	set_res;

	key_len = ft_strlen(key);
	var_idx = find_env_var_index(shell_state->env, key, key_len);
	if (shell_state->env && shell_state->env[var_idx] != NULL
		&& ft_strncmp(shell_state->env[var_idx], key, key_len) == 0
		&& shell_state->env[var_idx][key_len] == '=')
	{
		set_res = set_env_var(key, value, shell_state, false);
		if (set_res == 1)
			shell_state->last_exit_status = 0;
		else
			shell_state->last_exit_status = 1;
		return (shell_state->last_exit_status);
	}
	else
		return (-2);
}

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

static int	try_handle_env_assignment(t_ASTNode *cmd,
		t_shell_state *shell_state)
{
	char	*key;
	char	*value;
	int		parse_res;
	int		update_res;

	if (!cmd || !cmd->args || !cmd->args[0] || cmd->args[1] != NULL)
		return (-1);
	parse_res = get_assignment_parts(cmd->args[0], &key, &value);
	if (parse_res != 0)
		return (handle_parse_error(parse_res, key, value, shell_state));
	update_res = attempt_update_existing_env_var(key, value, shell_state);
	if (update_res == -2)
	{
		shell_state->last_exit_status = 0;
		free(key);
		free(value);
		return (-1);
	}
	free(key);
	free(value);
	return (update_res);
}

static int	execute_builtin_or_external(char **args, t_shell_state *shell_state)
{
	int	node_res;

	node_res = 0;
	if (ft_strncmp(args[0], "exit", 5) == 0)
		node_res = exit_command(args, shell_state);
	else if (ft_strncmp(args[0], "unset", 6) == 0)
		unset_command(args, shell_state);
	else if (ft_strncmp(args[0], "export", 7) == 0)
		export_command(args, shell_state);
	else if (ft_strncmp(args[0], "env", 4) == 0)
		export_command(args, shell_state);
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

	args = cmd->args;
	if (!args || !args[0])
		return (0);
	assignment_handler_res = try_handle_env_assignment(cmd, shell_state);
	if (assignment_handler_res >= 0)
		node_res = assignment_handler_res;
	else
		node_res = execute_builtin_or_external(args, shell_state);
	if (node_res != -1)
		reset_redirects(cmd, shell_state);
	return (node_res);
}
