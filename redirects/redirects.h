/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirects.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 11:38:10 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/04 17:50:39 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REDIRECTS_H
# define REDIRECTS_H

#include "../parse/parser.h"
#include "../minishell.h"
#include "fcntl.h"

// heredoc.c
int	read_heredoc(char *delimiter);
void	handle_heredoc(t_ASTNode *cmd, t_redir_node **curr, bool *error);
void	apply_heredoc(t_redir_node *heredoc, bool *error);

// redirects.c
int		open_redirfile(t_redir_node *redir);
void	set_target_fd(t_redir_node *redir);
int		stash_fd(t_redir_node *redir, t_redirects *redirects);
void	apply_redirections(t_ASTNode *cmd, t_redir_node **curr, bool *error);
int		redirects(t_ASTNode *cmd, t_shell_state *shell_state);

// redirects_utils.c
void	reset_redirects(t_ASTNode *cmd, t_shell_state *shell_state);

#endif