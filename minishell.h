/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/07 21:54:52 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:05:27 by lchuang          ###   ########.fr       */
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

typedef enum e_env_set_mode
{
	ENV_MODE_SET_ONLY,
	ENV_MODE_EXPORT,
	ENV_MODE_APPEND,
	ENV_MODE_APPEND_EXPORT
}								t_env_set_mode;

char							*ft_strncpy(char *dst, const char *src,
									size_t len);
void							free_split(char **array_string);
void							free_pipes(int **pipefd, int upto);
int								get_assignment_parts(const char *arg,
									char **key, char **value);
char							*join_path(const char *dir, const char *cmd);

t_env_var						*new_env_node(char *key, char *value,
									bool exported);
void							add_env_node_to_list(t_env_var **list_head,
									t_env_var *new_node);
void							free_env_list(t_env_var *list_head);
t_env_var						*find_env_node(t_env_var *list_head, char *key);
char							**convert_list_to_array(t_env_var *env_list);

int								initialize_environment(char **envp,
									t_shell_state *shell_state);
void							print_env(t_shell_state *shell_state);
void							print_export_format(t_shell_state *shell_state);
int								set_env_var(const char *raw_key,
									const char *value_str,
									t_shell_state *shell_state,
									t_env_set_mode mode);
int								is_valid_identifier(const char *str);
int								parse_export(const char *input, char **key,
									char **value, bool *is_append);

void							cd_command(char **args,
									t_shell_state *shell_state);
void							echo_command(char **args,
									t_shell_state *shell_state);
int								exit_command(char **args,
									t_shell_state *shell_state);
void							pwd_command(t_shell_state *shell_state);
void							export_command(char **args,
									t_shell_state *shell_state);
void							unset_command(char **args,
									t_shell_state *shell_state);
void							env_command(char **args,
									t_shell_state *shell_state);

void							expr_command(char **args,
									t_shell_state *shell_state);

void							execute_command(char **args,
									t_shell_state *shell_state);

int								node_command(t_ASTNode *cmd,
									t_shell_state *shell_state);
void							execute_pipe(t_ASTNode *ast,
									t_shell_state *shell_state);
int								execute_ast(t_ASTNode *ast,
									t_shell_state *shell_state);

void							set_signal(int argc, char **argv);
void							sigint_handler(int signum);
void							free_ast(t_ASTNode **node);
void							free_redirects(t_redirects **redirects);
void							update_pwd_vars(const char *to_set_oldpwd,
									t_shell_state *shell_state, int print_path);
char							*get_pwd_value(t_shell_state *shell_state);
char							*get_path_for_oldpwd(t_shell_state *shell_state,
									int *print_path);
char							*get_path_for_home_dir(char **args,
									t_shell_state *shell_state);
char							*get_env_path(char *path_env, const char *cmd);
char							*get_replacement_value(const char *var_name,
									t_shell_state *shell_state);
int								extract_key(const char *input, char **key,
									bool *is_append);

int								extract_value(const char *input,
									int key_len_from_extract_key, char **value,
									bool is_append);
int								handle_dot_stat_failure(char *filename,
									t_shell_state *shell_state);

int								try_handle_env_assignment(t_ASTNode *cmd,
									t_shell_state *shell_state);
char							*find_command_path(const char *cmd,
									t_shell_state *shell_state);
#endif