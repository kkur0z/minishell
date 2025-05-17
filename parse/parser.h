/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 10:10:17 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 15:10:44 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "../minishell.h"

// parser.c
t_redirects				*parse_redirects(t_Token **token);
t_ASTNode				*parse_command(t_Token **token);
t_ASTNode				*parse_pipeline(t_Token **token);
t_ASTNode				*parse_list(t_Token **token);

// parser_utils.c
size_t					count_tokens(t_Token *token);
size_t					count_strs(char **strs);
t_ASTNode				*new_ast_node(t_NodeType type, char **args,
							t_redirects *redirects);
void					merge_redirects(t_redirects **pre_cmd_redirects,
							t_redirects **redirects);

#endif