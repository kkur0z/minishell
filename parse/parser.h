/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:17 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/11 12:46:54 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

#include "../tokenize/tokenizer.h"
# define MAX_FD_TRACKED 10

typedef enum e_NodeType {
	NODE_COMMAND,
	NODE_PIPE,
	NODE_REDIRECT,
	NODE_SEQUENCE
}	t_NodeType;

typedef enum e_RedirType {
	REDIR_IN,
	REDIR_HEREDOC,
	REDIR_OUT,
	REDIR_APP,
	REDIR_ERR,
	REDIR_NULL
}	t_RedirType;

typedef struct s_redir_node {
	t_RedirType			type;
	char				*filename;
	int					file_fd;
	int					target_fd;
	int					stashed_fd;
	char				*delimiter;
	bool				quoted_delimiter;
	struct s_redir_node	*next;
}	t_redir_node;

typedef struct s_redirects {
	t_redir_node	*head;
	size_t			count;
	bool			fd_stash_status[MAX_FD_TRACKED];
}	t_redirects;

typedef struct s_ASTNode {
	t_NodeType	type;
	char		**args;
	t_redirects	*redirects;
	struct		s_ASTNode *left;
	struct		s_ASTNode *right;
}	t_ASTNode;

// parser.c 
t_redirects	*parse_redirects(t_Token **token);
t_ASTNode	*parse_command(t_Token **token);
t_ASTNode	*parse_pipeline(t_Token **token);
t_ASTNode	*parse_list(t_Token **token);

// parser_utils.c
size_t		count_tokens(t_Token *token);
size_t		count_strs(char **strs);
void		merge_redirects(t_redirects **pre_cmd_redirects, t_redirects **redirects);
void		free_redirects(t_redirects **redirects);
void		free_AST(t_ASTNode **node);

// To be removed

void print_ast(t_ASTNode *node, int depth);

#endif