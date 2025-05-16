/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid_token_sequence.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 14:44:22 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/16 20:35:19 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	check_pipe(t_Token *prev, t_Token *current)
{
	if (current && ft_strncmp(current->word, "|", 1) == 0
		&& prev && prev->kind != TK_WORD)
	{
		ft_putstr_fd("bash: syntax error near unexpected token `|'\n",
			STDERR_FILENO);
		return (false);
	}
	return (true);
}

static bool	check_operator(t_Token *prev, t_Token *current)
{
	if (prev && prev->kind == TK_OPERATOR
		&& ft_strncmp(current->word, "|", 1) != 0
		&& (current->kind == TK_OPERATOR || current->kind == TK_EOF))
	{
		ft_putstr_fd("bash: syntax error near unexpected token `",
			STDERR_FILENO);
		ft_putstr_fd(prev->word, STDERR_FILENO);
		ft_putstr_fd("'\n", STDERR_FILENO);
		return (false);
	}
	return (true);
}

static bool	check_redirection(t_Token *prev, t_Token *current)
{
	if (prev && prev->kind == TK_REDIRECTION
		&& current->kind != TK_WORD)
	{
		ft_putstr_fd("bash: syntax error near unexpected token `",
			STDERR_FILENO);
		if (current->kind == TK_EOF)
			ft_putstr_fd("newline'\n", STDERR_FILENO);
		else
		{
			ft_putstr_fd(current->word, STDERR_FILENO);
			ft_putstr_fd("'\n", STDERR_FILENO);
		}
		return (false);
	}
	return (true);
}

static bool	check_last_token(t_Token *prev, int tk_count)
{
	if (prev && ft_strncmp(prev->word, ";", 1) == 0 && tk_count > 1)
		return (true);
	if (prev && prev->kind == TK_OPERATOR)
	{
		ft_putstr_fd("bash: syntax error near unexpected token `",
			STDERR_FILENO);
		ft_putstr_fd(prev->word, STDERR_FILENO);
		ft_putstr_fd("'\n", STDERR_FILENO);
		return (false);
	}
	if (prev && prev->kind == TK_REDIRECTION)
	{
		ft_putstr_fd("bash: syntax error near unexpected token `newline'\n",
			STDERR_FILENO);
		return (false);
	}
	return (true);
}

bool	is_valid_token_sequence(t_Token *tokens, int tk_counter)
{
	t_Token	*current;
	t_Token	*prev;

	current = tokens;
	prev = NULL;
	while (current && current->kind != TK_EOF)
	{
		if (check_operator(prev, current) == false)
			return (false);
		if (check_pipe(prev, current) == false)
			return (false);
		if (check_redirection(prev, current) == false)
			return (false);
		prev = current;
		current = current->next;
	}
	if (check_last_token(prev, tk_counter) == false)
		return (false);
	return (true);
}
