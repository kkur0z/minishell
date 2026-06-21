/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/07 21:54:52 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:28:03 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <fcntl.h>
# include <limits.h>
# include <signal.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <errno.h>
# include <unistd.h>
# include "defined.h"
# include "expand/expand.h"
# include "env/env.h"
# include "libft.h"
# include "parse/parser.h"
# include "redirects/redirects.h"
# include "signal/signal.h"
# include "tokenize/tokenizer.h"
# include <readline/history.h>
# include <readline/readline.h>

# define INTERACTIVE 0
# define EXECUTING 1

# define NUM_OPERATORS 11
# define NUM_REDIR_SYMBOLS 5

extern volatile sig_atomic_t	g_signal_status;

// main
int								execute_ast(t_ASTNode *ast,
									t_shell_state *shell_state);
void							set_signal(int argc, char **argv);
void							free_ast(t_ASTNode **node);
void							free_redirects(t_redirects **redirects);
// utils
void							free_pipes(int **pipefd, int upto);
int								get_assignment_parts(const char *arg,
									char **key, char **value);
int								extract_key(const char *input, char **key,
									bool *is_append);
int								extract_value(const char *input,
									int key_len_from_extract_key, char **value,
									bool is_append);
// execute
void							free_split(char **array_string);
char							*join_path(const char *dir, const char *cmd);
void							execute_command(char **args,
									t_shell_state *shell_state);
char							*find_command_path(const char *cmd,
									t_shell_state *shell_state);
// cd
void							cd_command(char **args,
									t_shell_state *shell_state);
// echo
void							echo_command(char **args,
									t_shell_state *shell_state);
// exit
int								exit_command(char **args,
									t_shell_state *shell_state);
// pwd
void							pwd_command(t_shell_state *shell_state);
// expr
void							expr_command(char **args,
									t_shell_state *shell_state);
// command
int								node_command(t_ASTNode *cmd,
									t_shell_state *shell_state);
int								try_handle_env_assignment(t_ASTNode *cmd,
									t_shell_state *shell_state);
int								handle_dot_stat_failure(char *filename,
									t_shell_state *shell_state);
// pipe
void							execute_pipe(t_ASTNode *ast,
									t_shell_state *shell_state);
// signal
void							sigint_handler(int signum);

#endif
