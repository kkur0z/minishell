/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/07 21:54:52 by lchuang           #+#    #+#             */
/*   Updated: 2025/03/28 21:09:02 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include "parse/parser.h"
# include "tokenize/tokenizer.h"
# include "redirects/redirects.h"
# include <readline/history.h>
# include <readline/readline.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <unistd.h>
# include <signal.h>

extern int	g_last_exit_status;

char		*ft_strncpy(char *dst, const char *src, size_t len);

void		cd_command(char **args);
int			execute_command(char **args);
void		echo_command(char **args);
int			node_command(t_ASTNode *cmd, char ***env);

int			export_command(char **args, char ***env);
int			unset_command(char **args, char ***env);
void		print_env(char **env);
int			set_env_var(char ***env, const char *key, const char *value);
char		**duplicate_env(char **envp);
int			parse_export(const char *input, char **key, char **value);
void		free_split(char **array_string);

int			check_command(char *input, char ***env);
int			execute_pipe(t_ASTNode *ast, char **env);
int			execute_ast(t_ASTNode *ast, char ***env);
char		*expand_variable(char *input);

int			is_valid_identifier(const char *str);
char		**duplicate_env(char **envp);
char		**realloc_env(char **env, int new_size);
void		free_env(char **env);

#endif