/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/27 09:13:57 by kkurose           #+#    #+#             */
/*   Updated: 2025/02/27 09:28:22 by kkurose          ###   ########.fr       */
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
