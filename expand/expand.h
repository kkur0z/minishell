/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/28 21:38:13 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 15:07:58 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPAND_H
# define EXPAND_H

# include "../minishell.h"

// expand_utils.c
void	append_char(char **s, char c);
bool	is_variable(char *s);
void	expand_variable_str(char **dst, char **rest, char *p,
			t_shell_state *shell_state);

// expand.c
void	expand_var(t_ASTNode *node, t_shell_state *shell_state);
void	expand(t_ASTNode *node, t_shell_state *shell_state);

// handle_quotes.c
void	append_single_quote(char **dst, char **rest, char *p);
void	append_double_quote(char **dst, char **rest, char *p,
			t_shell_state *shell_state);
void	remove_single_quote(char **dst, char **rest, char *p);
void	remove_double_quote(char **dst, char **rest, char *p);
char	*remove_quotes(char *arg);

// quote_removal.c
void	quote_removal(t_ASTNode *node);
void	cmd_args_quote_removal(t_ASTNode *node);
void	redir_paths_quote_removal(t_ASTNode *node);
void	expand_quote_removal(t_ASTNode *node);
#endif