/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_redirects.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 14:56:04 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/11 14:29:59 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"
#include "../minishell.h"

t_redirects	*init_redirects(void)
{
	t_redirects	*redirects;
	size_t		i;
	
	redirects = (t_redirects *)malloc(sizeof(t_redirects));
	if (!redirects)
		return (NULL);
	redirects->head = NULL;
	redirects->count = 0;
	i = 0;
	while (i < MAX_FD_TRACKED) 
	{
		redirects->fd_stash_status[i] = false;
		i++;
	}
	return (redirects);
}

t_redir_node	*new_redir_node(t_RedirType type, char *word)
{
	t_redir_node	*node;
	char			*delimiter_input;

	node = (t_redir_node *)malloc(sizeof(t_redir_node));
	if (!node)
		return (NULL);
	node->type = type;
	node->filename = NULL;
	node->delimiter = NULL;
	node->quoted_delimiter = false;
	if (type == REDIR_HEREDOC)
	{
		delimiter_input = strdup(word);
		node->delimiter = remove_quotes(delimiter_input);
		if (strcmp(word, node->delimiter) != 0)
			node->quoted_delimiter = true;
		// printf("quote_delimiter: %d\n", node->quoted_delimiter);
	}
	else
		node->filename = strdup(word);
	node->file_fd = -1;
	node->target_fd = -1;
	node->stashed_fd = -1;
	node->next = NULL;
	return (node);
}

t_RedirType	set_redirtype(t_Token **token)
{
	t_RedirType	type;
	if (strcmp((*token)->word, "<") == 0)
		type = REDIR_IN;
	else if (strcmp((*token)->word, "<<") == 0)
		type = REDIR_HEREDOC;
	else if (strcmp((*token)->word, ">") == 0)
		type = REDIR_OUT;
	else if (strcmp((*token)->word, ">>") == 0)
		type = REDIR_APP;
	else if (strcmp((*token)->word, "2>") == 0)
		type = REDIR_ERR;
	else
		return (REDIR_NULL);
	(*token) = (*token)->next;
	return (type);
}

void	add_redir_node(t_redirects *redirects, t_redir_node *new_node, t_Token **token)
{
	t_redir_node	*curr;

	if (!redirects->head)
		redirects->head = new_node;
	else
	{
		curr = redirects->head;
		while (curr->next)
			curr = curr->next;
		curr->next = new_node;
	}
	redirects->count++;
	(*token) = (*token)->next;
	return ;
}

t_redirects	*parse_redirects(t_Token **token)
{
	t_redirects		*redirects;
	t_RedirType		type;
	t_redir_node	*new_node;

	if (!token || !(*token) || (*token)->kind != TK_REDIRECTION)
		return (NULL);
	redirects = init_redirects();
	if (!redirects)
		return (NULL);
	while (*token && (*token)->kind == TK_REDIRECTION)
	{
		type = set_redirtype(token);
		if (!*token || (*token)->kind != TK_WORD)
		{
			printf("bash: syntax error near redirection symbol\n");
			free_redirects(&redirects);
			return (NULL);
		}
		new_node = new_redir_node(type, (*token)->word);
		if (!new_node)
			return (NULL);
		add_redir_node(redirects, new_node, token);
	}
	return (redirects);
}
