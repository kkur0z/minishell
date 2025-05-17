/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_removal.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:06:48 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 03:04:25 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "expand.h"

void	cmd_args_quote_removal(t_ASTNode *node)
{
	int				i;
	char			*new_arg;

	if (!(node->args))
		return ;
	i = 0;
	while (node->args[i])
	{
		new_arg = remove_quotes(node->args[i]);
		node->args[i++] = new_arg;
	}
}

void	redir_paths_quote_removal(t_ASTNode *node)
{
	t_redir_node	*curr;
	char			*new_path;

	if (!(node->redirects) || !(node->redirects->head))
		return ;
	curr = node->redirects->head;
	while (curr)
	{
		if (curr->filename)
		{
			new_path = remove_quotes(curr->filename);
			curr->filename = new_path;
		}
		curr = curr->next;
	}
}

static void	quote_removal(t_ASTNode *node)
{
	cmd_args_quote_removal(node);
	redir_paths_quote_removal(node);
}

void	expand_quote_removal(t_ASTNode *node)
{
	if (!node)
		return ;
	quote_removal(node);
	if (node->left)
		expand_quote_removal(node->left);
	if (node->right)
		expand_quote_removal(node->right);
}
