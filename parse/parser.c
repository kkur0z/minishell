/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:05 by kkurose           #+#    #+#             */
/*   Updated: 2025/04/10 18:16:33 by kkurose          ###   ########.fr       */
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

t_ASTNode *parse_command(t_Token **token) {
	size_t		count;
	// t_redirect	*redirects;
	t_redirects	*redirects;

	if (!token || !*token || (*token)->kind != TK_WORD)
		return NULL;

	count = count_tokens(*token);
	char **args = malloc(sizeof(char *) * (count + 1));
	int i = 0;
	while (*token && (*token)->kind == TK_WORD) {
		args[i++] = strdup((*token)->word);
		*token = (*token)->next;
	}
	args[i] = NULL;
	redirects = parse_redirects(token);
	return new_ast_node(NODE_COMMAND, args, redirects);
}

t_ASTNode	*parse_pipeline(t_Token **token)
{
	t_ASTNode	*left;
	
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
		// Create a PIPE node
		t_ASTNode	*pipe_node;

		pipe_node = new_ast_node(NODE_PIPE, NULL, NULL);
		pipe_node->left = left;
		pipe_node->right = right;
		left = pipe_node;  // Continue building the pipeline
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
        
		// Create a SEQUENCE, AND, or OR node
        t_ASTNode *seq_node = new_ast_node(type, NULL, NULL);
		seq_node->left = left;
		seq_node->right = right;
		left = seq_node;  // Continue building
    }
	*token = tmp;
    return left;
}
