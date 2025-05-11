/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_removal.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:06:48 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/11 13:43:01 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "expand.h"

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
		printf("malloc error\n");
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

void	cmd_args_quote_removal(t_ASTNode *node)
{
	int				i;
	char			*new_arg;
	
	if(!(node->args))
		return ;
	i = 0;
	while (node->args[i])
	{
		new_arg = remove_quotes(node->args[i]);
		node->args[i++] = new_arg;
	}
}

void	redir_paths_quote_removal(t_ASTNode *node)
{
	t_redir_node	*curr;
	char			*new_path;
	
	if (!(node->redirects) || !(node->redirects->head))
		return ;
	curr = node->redirects->head;
	while (curr)
	{
		if (curr->filename)
		{
			new_path = remove_quotes(curr->filename);
			curr->filename = new_path;
		}
		curr = curr->next;
	}
}

void	quote_removal(t_ASTNode *node)
{
	cmd_args_quote_removal(node);
	redir_paths_quote_removal(node);
}