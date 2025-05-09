/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 14:17:46 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/09 14:18:59 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	execute_command_node(t_ASTNode *ast, t_shell_state *shell_state)
{
	int	res;

	if (redirects(ast, shell_state) == 0)
	{
		res = node_command(ast, shell_state);
		if (res == -1)
			return (-1);
		return (0);
	}
	else
	{
		reset_redirects(ast, shell_state);
		return (0);
	}
}

int	execute_ast(t_ASTNode *ast, t_shell_state *shell_state)
{
	int	res;

	if (!ast)
		return (0);
	if (ast->type == NODE_COMMAND)
		return (execute_command_node(ast, shell_state));
	else if (ast->type == NODE_PIPE)
	{
		execute_pipe(ast, shell_state);
		return (0);
	}
	else if (ast->type == NODE_SEQUENCE)
	{
		res = execute_ast(ast->left, shell_state);
		if (res == -1)
			return (-1);
		res = execute_ast(ast->right, shell_state);
		if (res == -1)
			return (-1);
		return (0);
	}
	return (0);
}
