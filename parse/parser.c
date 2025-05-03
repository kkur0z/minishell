/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:05 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/04 01:12:13 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

t_ASTNode *new_ast_node(t_NodeType type, char **args, t_redirects *redirects) {
	t_ASTNode *node = (t_ASTNode *)malloc(sizeof(t_ASTNode));
	if (!node) {
		perror("malloc failed");
		exit(EXIT_FAILURE);
	}
	node->type = type;
	node->args = args;
	node->redirects = redirects;
	node->left = NULL;
	node->right = NULL;
	return node;
}

static char	**fill_cmd_args(t_Token **token, int count)
{
	char 	**args;
	int		i;
	
	args = malloc(sizeof(char *) * (count + 1));
	i =  0;
	while (*token && (*token)->kind == TK_WORD) {
		args[i++] = strdup((*token)->word);
		*token = (*token)->next;
	}
	args[i] = NULL;
	return (args);
}

void print_redirects(t_redirects *redirects)
{
    t_redir_node *curr;

    if (!redirects || !redirects->head)
    {
        printf("No redirects.\n");
        return;
    }
    curr = redirects->head;
    while (curr)
    {
        printf("Redirection Type: %d\n", curr->type);
        if (curr->filename)
            printf("Filename: %s\n", curr->filename);
        if (curr->delimiter)
            printf("Delimiter: %s\n", curr->delimiter);
        printf("File FD: %d\n", curr->file_fd);
        printf("Target FD: %d\n", curr->target_fd);
        printf("Stashed FD: %d\n", curr->stashed_fd);
        printf("----\n");
        curr = curr->next;
    }
}

t_ASTNode *parse_command(t_Token **token)
{
	t_redirects	*pre_cmd_redirects = NULL;
	t_redirects *redirects = NULL;
	char		**args;

	if (!token || !*token)
		return NULL;
	pre_cmd_redirects = NULL;
	redirects = NULL;
	if ((*token)->kind == TK_REDIRECTION)
		pre_cmd_redirects = parse_redirects(token);
	if (!*token || (*token)->kind != TK_WORD)
	{
		if (pre_cmd_redirects)
			free_redirects(&pre_cmd_redirects);
		return (NULL);
	}
	args = fill_cmd_args(token, count_tokens(*token));
	redirects = parse_redirects(token);
	merge_redirects(&pre_cmd_redirects, &redirects);
	return new_ast_node(NODE_COMMAND, args, redirects);
}

t_ASTNode	*parse_pipeline(t_Token **token)
{
	t_ASTNode	*left;
	t_ASTNode	*pipe_node;
	
	left = parse_command(token);
	if (!left)
		return NULL;
	while (*token && (*token)->kind == TK_OPERATOR && strcmp((*token)->word, "|") == 0)
	{
		*token = (*token)->next;
		t_ASTNode	*right = parse_command(token);
		if (!right)
		{
			fprintf(stderr, "Syntax error: expected command after pipe\n");
			return left;
		}
		pipe_node = new_ast_node(NODE_PIPE, NULL, NULL);
		pipe_node->left = left;
		pipe_node->right = right;
		left = pipe_node;
	}
	return left;
}

t_ASTNode *parse_list(t_Token **token) {
	t_ASTNode	*left;
	t_Token		*tmp;

	tmp = *token;
	left = parse_pipeline(token);
	if (!left)
		return NULL;
    while (*token && (*token)->kind == TK_OPERATOR) {
		t_NodeType type;
		if (strcmp((*token)->word, ";") == 0)
			type = NODE_SEQUENCE;
        // else if (strcmp((*token)->word, "&&") == 0)
        //     type = NODE_AND;
        // else if (strcmp((*token)->word, "||") == 0)
        //     type = NODE_OR;
		else
			break;
		*token = (*token)->next;
		t_ASTNode *right = parse_pipeline(token);
		if (!right) {
			// fprintf(stderr, "Syntax error: expected command after operator\n");
			*token = tmp;
			return left;
		}
		t_ASTNode *seq_node = new_ast_node(type, NULL, NULL);
		seq_node->left = left;
		seq_node->right = right;
		left = seq_node;
	}
	*token = tmp;
	return left;
}
