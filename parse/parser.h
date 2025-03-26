/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:17 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/26 14:35:15 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

#include "../tokenize/tokenizer.h"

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

typedef struct s_heredoc {
	char				*delimiter;
	struct s_heredoc	*next;
}	t_heredoc;

typedef struct s_redirect {
	t_RedirType	redirect_type;
	char		*filename;
	int			file_fd;
	int			target_fd;
	int			stashed_fd;
	t_heredoc	*heredoc_list;
}	t_redirect;

typedef struct s_ASTNode {
	t_NodeType	type;
	char		**args;
	t_redirect	*redirects;
	struct		s_ASTNode *left;
	struct		s_ASTNode *right;
}	t_ASTNode;

t_ASTNode	*parse_command(t_Token **token);
t_ASTNode	*parse_pipeline(t_Token **token);
t_ASTNode	*parse_redirection(t_Token **token);
t_ASTNode	*parse_list(t_Token **token);

size_t		count_tokens(t_Token *token);
void		free_AST(t_ASTNode **node);

#endif