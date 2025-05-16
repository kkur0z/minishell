/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/18 11:48:42 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/16 20:28:35 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static t_Token	*next_token(char **line)
{
	if (is_operator(*line))
		return (operator(line, *line));
	if (is_redirection(*line))
		return (redirection(line, *line));
	if (is_word(*line))
		return (word(line, *line));
	return (NULL);
}

static void	link_token(t_Token **curr, t_Token *next)
{
	(*curr)->next = next;
	*curr = next;
}

t_Token	*tokenizer(char *line)
{
	t_Token	head;
	t_Token	*curr;
	t_Token	*next;

	head.next = NULL;
	curr = &head;
	while (*line)
	{
		while (*line && is_blank(*line))
			line++;
		next = next_token(&line);
		if (!next && head.next)
			line++;
		else if (!next)
			return (free_tokens(head.next), NULL);
		else
			link_token(&curr, next);
	}
	curr->next = new_token(NULL, TK_EOF, '\0');
	if (!is_valid_token_sequence(head.next,
			token_counter(head.next, TK_EOF)))
		return (free_tokens(head.next), NULL);
	return (head.next);
}
