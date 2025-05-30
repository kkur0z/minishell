/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 19:25:42 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:26:31 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENV_H
# define ENV_H

# include "../minishell.h"

t_env_var	*new_env_node(char *key, char *value, bool exported);
void		add_env_node_to_list(t_env_var **list_head, t_env_var *new_node);
void		free_env_list(t_env_var *list_head);
t_env_var	*find_env_node(t_env_var *list_head, char *key);
char		**convert_list_to_array(t_env_var *env_list);
int			initialize_environment(char **envp, t_shell_state *shell_state);
void		print_env(t_shell_state *shell_state);
void		print_export_format(t_shell_state *shell_state);
int			set_env_var(const char *raw_key, const char *value_str,
				t_shell_state *shell_state, t_env_set_mode mode);
int			is_valid_identifier(const char *str);
int			parse_export(const char *input, char **key, char **value,
				bool *is_append);
void		export_command(char **args, t_shell_state *shell_state);
void		unset_command(char **args, t_shell_state *shell_state);
void		env_command(char **args, t_shell_state *shell_state);
void		update_pwd_vars(const char *to_set_oldpwd,
				t_shell_state *shell_state, int print_path);
char		*get_pwd_value(t_shell_state *shell_state);
char		*get_path_for_oldpwd(t_shell_state *shell_state, int *print_path);
char		*get_path_for_home_dir(char **args, t_shell_state *shell_state);
char		*get_env_path(char *path_env, const char *cmd);
char		*get_replacement_value(const char *var_name,
				t_shell_state *shell_state);
#endif