/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/07 21:54:52 by lchuang           #+#    #+#             */
/*   Updated: 2025/02/09 18:25:20 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <readline/history.h>
# include <readline/readline.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/wait.h>
# include <unistd.h>

char	*ft_strncpy(char *dst, const char *src, size_t len);
char	*ft_strdup(const char *s1);
void	*ft_memcpy(void *dst, const void *src, size_t n);
int		ft_strlen(const char *input);
int		ft_strncmp(const char *s1, const char *s2, int n);
char	*ft_strchr(const char *s, int c);

char	**split_input(const char *input, int c);
void	cd_command(char **args);
int		execute_command(char **args);

int		unset_command(char **args, char ***env);
void	print_env(char **env);
int		set_env_var(char ***env, const char *key, const char *value);
char	**duplicate_env(char **envp);
int		parse_export(const char *input, char **key, char **value);
void	free_split(char **array_string);

void	pipe_command(char *input, char **env);
void	check_command(char *input, char **env);
#endif