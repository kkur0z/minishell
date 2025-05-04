/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 21:38:13 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/04 22:08:21 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPAND_H
# define EXPAND_H

#include "../minishell.h"

// expand.c
void	append_char(char **s, char c);
void	expand(t_ASTNode *node);

// quote_removal.c
void	quote_removal(t_ASTNode *node);
void	cmd_args_quote_removal(t_ASTNode *node);
void	redir_paths_quote_removal(t_ASTNode *node);
#endif