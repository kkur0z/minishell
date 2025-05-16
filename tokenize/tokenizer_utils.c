/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 20:07:10 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 00:01:13 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

t_Token	*new_token(char *word, t_TokenKind kind, char quote_type)
{
	t_Token	*token;

	token = (t_Token *)malloc(sizeof(t_Token));
	if (!token)
	{
		perror("new token generation failed\n");
		exit(EXIT_FAILURE);
	}
	if (word)
	{
		token->word = ft_strdup(word);
		free(word);
		if (!token->word)
		{
			free(token);
			perror("word allocation failed\n");
			exit(EXIT_FAILURE);
		}
	}
	else
		token->word = NULL;
	token->kind = kind;
	token->quote_type = quote_type;
	token->next = NULL;
	return (token);
}

bool	is_blank(char c)
{
	return (c && ft_strchr(" \t\n", c));
}

bool	is_metacharacter(char c)
{
	return (c && (is_blank(c) || ft_strchr("|&;()<>", c)));
}

int	token_counter(t_Token *current, t_TokenKind tk_kind)
{
	int		tk_count;

	if (!current)
		return (0);
	tk_count = 0;
	while (current && current->kind != TK_EOF)
	{
		if ((tk_kind && current->kind == tk_kind) || tk_kind == TK_EOF)
			tk_count++;
		current = current->next;
	}
	return (tk_count);
}

void	free_tokens(t_Token *token)
{
	t_Token	*next;

	while (token)
	{
		next = token->next;
		free(token->word);
		free(token);
		token = next;
	}
}
