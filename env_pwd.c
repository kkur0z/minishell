/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_pwd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 10:40:00 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/28 10:41:03 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	update_pwd_vars(const char *current_pwd_val_to_set_as_oldpwd,
		t_shell_state *shell_state, int print_path)
{
	char	new_pwd_buffer[4096];

	if (getcwd(new_pwd_buffer, sizeof(new_pwd_buffer)) != NULL)
	{
		if (current_pwd_val_to_set_as_oldpwd)
			set_env_var("OLDPWD", current_pwd_val_to_set_as_oldpwd, shell_state,
				ENV_MODE_EXPORT);
		else
			set_env_var("OLDPWD", "", shell_state, ENV_MODE_EXPORT);
		set_env_var("PWD", new_pwd_buffer, shell_state, ENV_MODE_EXPORT);
		shell_state->last_exit_status = 0;
		if (print_path)
			ft_putendl_fd(new_pwd_buffer, STDOUT_FILENO);
		free((void *)current_pwd_val_to_set_as_oldpwd);
	}
	else
	{
		ft_putstr_fd("minishell:", STDERR_FILENO);
		ft_putstr_fd("cd: error retrieving current directory: getcwd: ",
			STDERR_FILENO);
		ft_putendl_fd(strerror(errno), STDERR_FILENO);
		shell_state->last_exit_status = 1;
	}
}

char	*get_current_pwd_value(t_shell_state *shell_state)
{
	t_env_var	*pwd_node;
	char		*current_pwd;

	current_pwd = NULL;
	pwd_node = find_env_node(shell_state->env_list, "PWD");
	if (pwd_node && pwd_node->value)
		current_pwd = ft_strdup(pwd_node->value);
	return (current_pwd);
}

char	*get_path_for_oldpwd(t_shell_state *shell_state, int *print_path)
{
	t_env_var	*env_node;
	char		*oldpwd_val;

	env_node = find_env_node(shell_state->env_list, "OLDPWD");
	if (!env_node || !env_node->value)
	{
		ft_putstr_fd("minishell: cd: OLDPWD not set\n", STDERR_FILENO);
		shell_state->last_exit_status = 1;
		return (NULL);
	}
	*print_path = 1;
	oldpwd_val = env_node->value;
	return (ft_strdup(oldpwd_val));
}

char	*get_path_for_home_dir(char **args, t_shell_state *shell_state)
{
	t_env_var	*env_node;
	char		*home_path_val;
	char		*result_path;

	env_node = find_env_node(shell_state->env_list, "HOME");
	if (!env_node || !env_node->value)
	{
		ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
		shell_state->last_exit_status = 1;
		return (NULL);
	}
	home_path_val = env_node->value;
	result_path = NULL;
	if (!args[1])
		result_path = ft_strdup(home_path_val);
	else if (args[1][1] == '\0')
		result_path = ft_strdup(home_path_val);
	else if (args[1][1] == '/')
		result_path = join_path(home_path_val, args[1] + 2);
	return (result_path);
}
