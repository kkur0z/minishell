/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:05 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/26 16:21:03 by kkurose          ###   ########.fr       */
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

// t_redirect	*init_redirs(void)
// {
// 	t_redirect	*redirects;
// 	size_t		i;

// 	redirects = (t_redirect *)malloc(sizeof(t_redirect) * 3);
// 	i = 0;
// 	while (i < 3)
// 	{
// 		redirects[i].redirect_type = REDIR_NULL;
// 		redirects[i].filename = NULL;
// 		redirects[i].file_fd = -1;
// 		redirects[i].target_fd = -1;
// 		redirects[i].stashed_fd = -1;
// 		redirects[i].heredoc_list = NULL;
// 		i++;
// 	}
// 	return (redirects);
// }

// int		assign_redirtype(t_Token *token, t_redirect *redirects)
// {
// 	if (strcmp(token->word, "<") == 0)
// 	{
// 		redirects[0].redirect_type = REDIR_IN;
// 		return (0);
// 	}
// 	else if (strcmp(token->word, "<<") == 0)
// 	{
// 		redirects[0].redirect_type = REDIR_HEREDOC;
// 		return (0);
// 	}
// 	else if (strcmp(token->word, ">") == 0)
// 	{
// 		redirects[1].redirect_type = REDIR_OUT;
// 		return (1);
// 	}
// 	else if (strcmp(token->word, ">>") == 0)
// 	{
// 		redirects[1].redirect_type = REDIR_APP;
// 		return (1);
// 	}
// 	else
// 	{
// 		redirects[2].redirect_type = REDIR_ERR;
// 		return (2);
// 	}
// }

// void	build_heredoc_list(t_Token *token, t_redirect *redirects)
// {
// 	t_redirect	*redir;
// 	// t_heredoc	**heredoc_list;
// 	t_heredoc	*new_heredoc;
// 	t_heredoc	*cur;
	
// 	redir = &(redirects[STDIN_FILENO]);
// 	// *heredoc_list = redir->heredoc_list;
// 	new_heredoc = (t_heredoc *)malloc(sizeof(t_heredoc));
// 	if (!new_heredoc)
// 	{
// 		perror("new_heredoc malloc failed\n");
// 		return ;
// 	}
// 	new_heredoc->delimiter = strdup(token->word);
// 	new_heredoc->next = NULL;
// 	if (redir->heredoc_list == NULL)
// 		redir->heredoc_list = new_heredoc;
// 	else
// 	{
// 		cur = redir->heredoc_list;
// 		while (cur->next)
// 			cur = cur->next;
// 		cur->next = new_heredoc;	
// 	}
// }

// t_redirect	*parse_redirs(t_Token **token)
// {
// 	t_redirect	*redirects;
// 	int			i;
	
// 	if (!token || !*token || (*token)->kind != TK_REDIRECTION)
// 		return NULL;
	
// 	redirects = init_redirs();
// 	if (!redirects)
// 	{
// 		perror("redirects malloc failed\n");
// 		return (NULL);
// 	}
// 	while ((*token)->kind == TK_REDIRECTION)
// 	{
// 		i = assign_redirtype(*token, redirects);	
// 		(*token) = (*token)->next;

// 		if ((*token)->kind != TK_WORD)
// 		{
// 			// bash: syntax error near unexpected token `newline'
// 			printf("bash: syntax error near redirection symbol\n");
// 			return (NULL);
// 		}
// 		if (redirects[i].filename)
// 		{
// 			free(redirects[i].filename);
// 			redirects[i].filename = NULL;
// 		}
// 		if (redirects[i].redirect_type == REDIR_HEREDOC)
// 			build_heredoc_list(*token, redirects);
// 		else
// 			redirects[i].filename = strdup((*token)->word);
// 		(*token) = (*token)->next;
//  	}
// 	// t_heredoc	*heredoc_cur = redirects[0].heredoc_list;
// 	// int			index = 0;
// 	// while (heredoc_cur) {
// 	// 	printf("heredoc_cur[%d]->delimiter: %s\n", index, heredoc_cur->delimiter);
// 	// 	heredoc_cur = heredoc_cur->next;
// 	// 	index++;
// 	// }
// 	// printf("\n\n\n");
// 	return (redirects);
// }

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
			fprintf(stderr, "Syntax error: expected command after operator\n");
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
