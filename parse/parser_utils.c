/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 09:13:57 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/15 16:53:43 by kkurose          ###   ########.fr       */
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

static void	free_redirects(t_redirects *redirects)
{
	size_t		i;
	// t_redirects	*cur;

	if (!(redirects))
		return ;
	i = 0;
	// cur = *redirects;
	while (i < 3)
	{
		if (redirects[i].filename)
		{
			printf("inside if-statement\n");
			// printf("redirects[%zu]->filename: %s\n", i, redirects[i]->filename);
			// free(redirects[i]->filename);
		}
			
		i++;
	}
	free(redirects);
	return ;
}

#include <stdio.h>

void	free_AST(t_ASTNode **node)
{
	char		**args;
	t_redirects	*redirects;
	
	if (!*node)
		return ;
	args = (*node)->args;
	redirects = (*node)->redirects;
	if (args)
		free_strs(args, count_strs(args));
	if (redirects)
	{
		free_redirects(redirects);
		if (!redirects)
			printf("ridirects freed\n");
	}
	// free_AST(t_ASTNode &left);
	// free_AST(t_ASTNode &right);
	free_AST(&(*node)->left);
	free_AST(&(*node)->right);
}

// int	main(int argc, char *argv[]) {
// 	(void)argc;

// 	printf("count_strs: %zu\n", count_strs(argv));
// 	return (0);
// }