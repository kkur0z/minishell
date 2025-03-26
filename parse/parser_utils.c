/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 09:13:57 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/26 16:14:31 by kkurose          ###   ########.fr       */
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

// static void	free_redirects(t_redirect **redirects)
// {
// 	size_t		i;

// 	if (!(redirects) || !(*redirects))
// 		return ;
// 	i = 0;
// 	while (i < 3)
// 	{
// 		if ((*redirects)[i].filename)
// 		{
// 			free((*redirects)[i].filename);
// 			(*redirects)[i].filename = NULL;
// 		}
// 		i++;
// 	}
// 	free(*redirects);
// 	*redirects = NULL;
// 	return ;
// }

// void	free_AST(t_ASTNode **node)
// {	
// 	if (!node || !*node)
// 		return ;
// 	if ((*node)->args)
// 		free_strs((*node)->args, count_strs((*node)->args));
// 	if ((*node)->redirects)
// 		free_redirects(&((*node)->redirects));
// 	free_AST(&((*node)->left));
// 	free_AST(&((*node)->right));

// 	free(*node);
// 	*node = NULL;
// }

void	free_redirects(t_redirects **redirects)
{
	printf("inside free_redirects\n");
	t_redir_node	*cur;
	t_redir_node	*next;

	if (!redirects || !(*redirects))
		return ;
	
	cur = (*redirects)->head;
	while (cur)
	{
		next = cur->next;
		if (cur->filename)
			free(cur->filename);
		if (cur->delimiter)
			free(cur->delimiter);
		free(cur);
		cur = next;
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
