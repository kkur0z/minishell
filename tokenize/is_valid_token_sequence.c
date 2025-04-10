/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid_token_sequence.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 14:44:22 by kkurose           #+#    #+#             */
/*   Updated: 2025/04/10 19:21:11 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static bool	check_pipe(t_Token *prev, t_Token *current)
{
	if (current && strcmp(current->word, "|") == 0 && prev && prev->kind != TK_WORD)
	{
		ft_putstr_fd("bash: syntax error near unexpected token `|'\n", STDERR_FILENO);
		return (false);
	}
	return (true);
}

// static bool	check_operator(t_Token *prev, t_Token *current, int tk_token)
static bool	check_operator(t_Token *prev, t_Token *current)
{
	if (prev && prev->kind == TK_OPERATOR && strcmp(current->word, "|") != 0
		&& (current->kind == TK_OPERATOR || current->kind == TK_EOF))
	{
		ft_putstr_fd("bash: syntax error near unexpected token `", STDERR_FILENO);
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
		ft_putstr_fd("bash: syntax error near unexpected token `", STDERR_FILENO);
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
	if (prev && strcmp(prev->word, ";") == 0 && tk_count > 1)
		return (true);
		// return ;
	if (prev && prev->kind == TK_OPERATOR)
	{
		ft_putstr_fd("bash: syntax error near unexpected token `", STDERR_FILENO);
		ft_putstr_fd(prev->word, STDERR_FILENO);
		ft_putstr_fd("'\n", STDERR_FILENO);
		return (false);
	}
	if (prev && prev->kind == TK_REDIRECTION)
	{
		ft_putstr_fd("bash: syntax error near unexpected token `newline'\n", STDERR_FILENO);
		return (false);
	}
	return (true);
}

bool	is_valid_token_sequence(t_Token *tokens, int tk_counter)
{
	t_Token	*current;
	t_Token	*prev;
	// int		word_tokens;
	
	current = tokens;
	prev = NULL;
	// word_tokens = token_counter(tokens, )
	while (current && current->kind != TK_EOF)
	{
		if (check_operator(prev, current) == false)
		{
			// printf("check_operator\n");
			return (false);
		}
		if (check_pipe(prev, current) == false)
		{
			// printf("check_pipe\n");
			return (false);
		}
		if (check_redirection(prev, current) == false)
		{
			// printf("check_redirection\n");
			return (false);
		}
		prev = current;
		current = current->next;
	}
	if (check_last_token(prev, tk_counter) == false)
	{
		// printf("check_last_token\n");
		return (false);
	}
	return (true);
}
