/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_quotes.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 02:34:29 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 02:35:25 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	append_single_quote(char **dst, char **rest, char *p)
{
	if (*p == SINGLE_QUOTE)
	{
		append_char(dst, *p++);
		while (*p != SINGLE_QUOTE)
		{
			if (*p == '\0')
			{
				ft_putstr_fd("Unclosed single quote", STDERR_FILENO);
				return ;
			}
			append_char(dst, *p++);
		}
		append_char(dst, *p++);
		*rest = p;
	}
	else
		ft_putstr_fd("Expected single quote", STDERR_FILENO);
}

void	append_double_quote(char **dst, char **rest,
	char *p, t_shell_state *shell_state)
{
	if (*p == DOUBLE_QUOTE)
	{
		append_char(dst, *p++);
		while (*p != DOUBLE_QUOTE)
		{
			if (*p == '\0')
			{
				ft_putstr_fd("Unclosed double quote", STDERR_FILENO);
				return ;
			}
			else if (is_variable(p))
				expand_variable_str(dst, &p, p, shell_state);
			else
				append_char(dst, *p++);
		}
		append_char(dst, *p++);
		*rest = p;
	}
	else
		ft_putstr_fd("Expected double quote", STDERR_FILENO);
}

void	remove_single_quote(char **dst, char **rest, char *p)
{
	if (*p == SINGLE_QUOTE)
	{
		p++;
		while (*p != SINGLE_QUOTE)
		{
			if (*p == '\0')
			{
				ft_putstr_fd("Unclosed single quote", STDERR_FILENO);
				return ;
			}
			append_char(dst, *p++);
		}
		p++;
		*rest = p;
	}
	else
		ft_putstr_fd("Expected single quote", STDERR_FILENO);
}

void	remove_double_quote(char **dst, char **rest, char *p)
{
	if (*p == DOUBLE_QUOTE)
	{
		p++;
		while (*p != DOUBLE_QUOTE)
		{
			if (*p == '\0')
			{
				ft_putstr_fd("Unclosed double quote\n", STDERR_FILENO);
				return ;
			}
			append_char(dst, *p++);
		}
		p++;
		*rest = p;
	}
	else
		ft_putstr_fd("Expected double quote\n", STDERR_FILENO);
}

char	*remove_quotes(char *arg)
{
	char	*new_word;
	char	*p;

	if (!arg)
		return (NULL);
	p = arg;
	new_word = calloc(1, sizeof(char));
	if (!new_word)
	{
		perror("malloc");
		return (NULL);
	}
	while (*p && !is_metacharacter(*p))
	{
		if (*p == SINGLE_QUOTE)
			remove_single_quote(&new_word, &p, p);
		else if (*p == DOUBLE_QUOTE)
			remove_double_quote(&new_word, &p, p);
		else
			append_char(&new_word, *p++);
	}
	free(arg);
	return (new_word);
}
