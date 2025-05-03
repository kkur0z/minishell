/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 09:13:57 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/04 01:08:45 by kkurose          ###   ########.fr       */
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

void	merge_redirects(t_redirects **pre_cmd_redirects, t_redirects **redirects)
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

void	free_AST(t_ASTNode **node)
{
	if (!node || !(*node))
		return ;
	if ((*node)->args)
		free_strs((*node)->args, count_strs((*node)->args));
	if ((*node)->redirects)
		free_redirects(&((*node)->redirects));
	free_AST(&((*node)->left));
	free_AST(&((*node)->right));
	free(*node);
	*node = NULL;
}
