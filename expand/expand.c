/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/26 00:46:10 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 15:59:46 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "expand.h"

static char	*expand_arg(char *arg, t_shell_state *shell_state)
{
	char	*new_word;
	char	*p;

	if (!arg)
		return (NULL);
	p = arg;
	new_word = ft_calloc(1, sizeof(char));
	if (!new_word)
	{
		perror("malloc");
		return (NULL);
	}
	while (*p && !is_metacharacter(*p))
	{
		if (*p == SINGLE_QUOTE)
			append_single_quote(&new_word, &p, p);
		else if (*p == DOUBLE_QUOTE)
			append_double_quote(&new_word, &p, p, shell_state);
		else if (is_variable(p))
			expand_variable_str(&new_word, &p, p, shell_state);
		else
			append_char(&new_word, *p++);
	}
	free(arg);
	return (new_word);
}

static void	expand_args(t_ASTNode *node, t_shell_state *shell_state)
{
	int		i;
	char	*new_arg;

	i = 0;
	if (node->args == NULL)
		return ;
	while (node->args[i] != NULL)
	{
		new_arg = expand_arg(node->args[i], shell_state);
		node->args[i++] = new_arg;
	}
}

static void	expand_redir_path(t_ASTNode *node, t_shell_state *shell_state)
{
	t_redir_node	*curr;

	if (!node || !node->redirects || !node->redirects->head)
		return ;
	curr = node->redirects->head;
	while (curr)
	{
		if (curr->filename)
			curr->filename = expand_arg(curr->filename, shell_state);
		curr = curr->next;
	}
}

void	expand_var(t_ASTNode *node, t_shell_state *shell_state)
{
	if (node)
	{
		expand_args(node, shell_state);
		expand_redir_path(node, shell_state);
	}
	if (node->left)
		expand_var(node->left, shell_state);
	if (node->right)
		expand_var(node->right, shell_state);
}

void	expand(t_ASTNode *node, t_shell_state *shell_state)
{
	if (!node)
		return ;
	expand_var(node, shell_state);
	expand_quote_removal(node);
}
