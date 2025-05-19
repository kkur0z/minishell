/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:05 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/19 07:35:39 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static char	**fill_cmd_args(t_Token **token, int count)
{
	char	**args;
	int		i;

	args = malloc(sizeof(char *) * (count + 1));
	if (!args)
		return (NULL);
	i = 0;
	while (*token && (*token)->kind == TK_WORD)
	{
		args[i++] = ft_strdup((*token)->word);
		*token = (*token)->next;
	}
	args[i] = NULL;
	return (args);
}

t_ASTNode	*parse_command(t_Token **token)
{
	t_redirects	*pre_cmd_redirects;
	t_redirects	*redirects;
	char		**args;

	pre_cmd_redirects = NULL;
	redirects = NULL;
	if (!token || !*token)
		return (NULL);
	if ((*token)->kind == TK_REDIRECTION)
		pre_cmd_redirects = parse_redirects(token);
	if (!*token || (*token)->kind != TK_WORD)
	{
		if (!pre_cmd_redirects)
			return (NULL);
		return (new_ast_node(NODE_REDIRECT, NULL, pre_cmd_redirects));
	}
	else
	{
		args = fill_cmd_args(token, count_tokens(*token));
		if (!args)
			return (free_redirects(&pre_cmd_redirects), NULL);
	}
	redirects = parse_redirects(token);
	merge_redirects(&pre_cmd_redirects, &redirects);
	return (new_ast_node(NODE_COMMAND, args, redirects));
}

t_ASTNode	*parse_pipeline(t_Token **token)
{
	t_ASTNode	*left;
	t_ASTNode	*right;
	t_ASTNode	*pipe_node;

	left = parse_command(token);
	if (!left)
		return (NULL);
	while (*token && (*token)->kind == TK_OPERATOR && ft_strcmp((*token)->word,
			"|") == 0)
	{
		*token = (*token)->next;
		right = parse_command(token);
		if (!right)
		{
			ft_putstr_fd("Syntax error: expected command after pipe\n",
				STDERR_FILENO);
			return (left);
		}
		pipe_node = new_ast_node(NODE_PIPE, NULL, NULL);
		pipe_node->left = left;
		pipe_node->right = right;
		left = pipe_node;
	}
	return (left);
}

static int	is_sequence_token(t_Token *token, t_NodeType *type)
{
	if (token && token->kind == TK_OPERATOR && ft_strcmp(token->word, ";") == 0)
		return (*type = NODE_SEQUENCE, true);
	return (false);
}

t_ASTNode	*parse_list(t_Token **token)
{
	t_ASTNode	*left;
	t_ASTNode	*right;
	t_ASTNode	*seq_node;
	t_Token		*curr;
	t_NodeType	type;

	curr = *token;
	left = parse_pipeline(token);
	if (!left)
		return (NULL);
	while (is_sequence_token(*token, &type))
	{
		*token = (*token)->next;
		right = parse_pipeline(token);
		if (!right)
			return (*token = curr, left);
		seq_node = new_ast_node(type, NULL, NULL);
		seq_node->left = left;
		seq_node->right = right;
		left = seq_node;
	}
	*token = curr;
	return (left);
}
