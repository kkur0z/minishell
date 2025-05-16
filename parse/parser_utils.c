/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 09:13:57 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/16 18:21:45 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

size_t	count_tokens(t_Token *token)
{
	size_t	res;

	res = 0;
	while (token->kind == TK_WORD)
	{
		res++;
		token = token->next;
	}
	return (res);
}

size_t	count_strs(char **strs)
{
	size_t	count;

	count = 0;
	while (strs[count])
		count++;
	return (count);
}

t_ASTNode	*new_ast_node(t_NodeType type, char **args, t_redirects *redirects)
{
	t_ASTNode	*node;

	node = (t_ASTNode *)malloc(sizeof(t_ASTNode));
	if (!node)
	{
		perror("malloc failed");
		exit(EXIT_FAILURE);
	}
	node->type = type;
	node->args = args;
	node->redirects = redirects;
	node->left = NULL;
	node->right = NULL;
	return (node);
}

void	merge_redirects(t_redirects **pre_cmd_redirects,
	t_redirects **redirects)
{
	t_redir_node	*curr;

	if (!pre_cmd_redirects || !*pre_cmd_redirects || !redirects)
		return ;
	if (*redirects)
	{
		curr = (*pre_cmd_redirects)->head;
		while (curr && curr->next)
			curr = curr->next;
		curr->next = (*redirects)->head;
		(*redirects)->head = (*pre_cmd_redirects)->head;
		(*pre_cmd_redirects)->head = NULL;
		free(*pre_cmd_redirects);
		*pre_cmd_redirects = NULL;
	}
	else
	{
		*redirects = *pre_cmd_redirects;
		*pre_cmd_redirects = NULL;
	}
	return ;
}
