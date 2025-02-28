/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:17 by kkurose           #+#    #+#             */
/*   Updated: 2025/02/27 09:23:07 by kkurose          ###   ########.fr       */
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

typedef struct s_ASTNode {
	t_NodeType	type;
	char		**args;
	char		*filename;
	int			redirect_type;
	struct		s_ASTNode *left;
	struct		s_ASTNode *right;
}	t_ASTNode;

t_ASTNode	*parse_command(t_Token **token);
t_ASTNode	*parse_pipeline(t_Token **token);
t_ASTNode	*parse_redirection(t_Token **token);
t_ASTNode	*parse_list(t_Token **token);

size_t		count_tokens(t_Token *token);

#endif