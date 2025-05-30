/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 14:17:46 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:33:39 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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
	if (ast->type == NODE_REDIRECT)
	{
		redirects(ast, shell_state);
		reset_redirects(ast, shell_state);
	}
	if (ast->type == NODE_COMMAND)
		return (execute_command_node(ast, shell_state));
	else if (ast->type == NODE_PIPE)
		return (execute_pipe(ast, shell_state), 0);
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

void	free_redirects(t_redirects **redirects)
{
	t_redir_node	*curr;
	t_redir_node	*next;

	if (!redirects || !(*redirects))
		return ;
	curr = (*redirects)->head;
	while (curr)
	{
		next = curr->next;
		if (curr->file_fd != -1)
			close(curr->file_fd);
		if (curr->filename)
			free(curr->filename);
		if (curr->delimiter)
			free(curr->delimiter);
		free(curr);
		curr = next;
	}
	free(*redirects);
	*redirects = NULL;
	return ;
}

char	**free_strs(char **strs, size_t i)
{
	while (i-- > 0)
		free(strs[i]);
	free(strs);
	return (NULL);
}

void	free_ast(t_ASTNode **node)
{
	if (!node || !(*node))
		return ;
	if ((*node)->args)
		free_strs((*node)->args, count_strs((*node)->args));
	if ((*node)->redirects)
		free_redirects(&((*node)->redirects));
	free_ast(&((*node)->left));
	free_ast(&((*node)->right));
	free(*node);
	*node = NULL;
}
