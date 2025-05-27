/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/07 21:54:52 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 21:33:01 by lchuang          ###   ########.fr       */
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

char							*ft_strncpy(char *dst, const char *src,
									size_t len);

void							cd_command(char **args,
									t_shell_state *shell_state);
void							execute_command(char **args,
									t_shell_state *shell_state);
void							echo_command(char **args,
									t_shell_state *shell_state);
int								node_command(t_ASTNode *cmd,
									t_shell_state *shell_state);
int								exit_command(char **args,
									t_shell_state *shell_state);
void							pwd_command(t_shell_state *shell_state);

void							export_command(char **args,
									t_shell_state *shell_state);
void							unset_command(char **args,
									t_shell_state *shell_state);
void							print_env(char **env);
int								set_env_var(const char *key, const char *value,
									t_shell_state *shell_state, bool is_append);
char							**duplicate_env(char **envp);
int								parse_export(const char *input, char **key,
									char **value, bool *is_append);
void							free_split(char **array_string);
void							free_pipes(int **pipefd, int upto);
int								find_env_var_index(char **env_list,
									const char *key, int key_len);
char							*ms_join_key_value(const char *key,
									const char *value_str);

int								check_command(char *input, char ***env);
void							execute_pipe(t_ASTNode *ast,
									t_shell_state *shell_state);
int								execute_ast(t_ASTNode *ast,
									t_shell_state *shell_state);
char							*find_env_var_in_state(char **env_list,
									const char *var_name);

int								is_valid_identifier(const char *str);
char							**duplicate_env(char **envp);
char							**realloc_env(char **env, int new_size);
void							free_env(char **env);

void							set_signal(int argc, char **argv);
void							sigint_handler(int signum);
int								get_assignment_parts(const char *arg,
									char **key, char **value);
void							free_redirects(t_redirects **redirects);
void							free_ast(t_ASTNode **node);
char							*join_path(const char *dir, const char *cmd);
void							expr_command(char **args, t_shell_state *shell_state);
int								update_existing_var(char **env, const char *key,const char *val_str, bool is_append);
int								handle_new_var(const char *key, const char *val_str,
		t_shell_state *shell_state);
char	*prepare_appended_value_entry(const char *current_env_str,
		const char *key, const char *val_str);
char	*prepare_set_value_entry(const char *key, const char *val_str);

#endif