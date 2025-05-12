/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirects.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/20 11:38:10 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/11 15:10:20 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REDIRECTS_H
# define REDIRECTS_H

#include "../parse/parser.h"
#include "../minishell.h"
#include "fcntl.h"

// heredoc.c
int		read_heredoc(char *delimiter, bool is_quoted_delimiter, t_shell_state *shell_state);
void	handle_heredoc(t_ASTNode *cmd, t_redir_node **curr, bool *error, t_shell_state *shell_state);
void	apply_heredoc(t_redir_node *heredoc, bool *error);

// heredoc_utils.c
int		setup_signal_ignore(struct sigaction *sa_restore);
void	restore_signal(struct sigaction *sa_restore);
// void	heredoc_child_process(char *delimiter, bool is_quoted_delimiter, int *pfd);
void	heredoc_child_process(char *delimiter, bool is_quoted_delimiter, int *pfd, t_shell_state *shell_state);
int		handle_heredoc_exit_status(int status, int read_fd);

// redirects.c
int		open_redirfile(t_redir_node *redir, t_shell_state *shell_state);
void	set_target_fd(t_redir_node *redir);
int		stash_fd(t_redir_node *redir, t_redirects *redirects);
void	apply_redirections(t_ASTNode *cmd, t_redir_node **curr, bool *error, t_shell_state *shell_state);
int		redirects(t_ASTNode *cmd, t_shell_state *shell_state);

// redirects_utils.c
void	reset_redirects(t_ASTNode *cmd, t_shell_state *shell_state);

#endif