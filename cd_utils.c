/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 16:24:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/17 16:23:51 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static const char	*get_cd_path(char **args, t_shell_state *shell_state,
		int *print_path)
{
	const char	*path;

	*print_path = 0;
	if (!args[1] || (args[1] && ft_strncmp(args[1], "~", 1) == 0))
	{
		path = find_env_var_in_state(shell_state->env, "HOME");
		if (!path)
		{
			ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
			return (shell_state->last_exit_status = 1, NULL);
		}
	}
	else if (args[1] && ft_strncmp(args[1], "-", 1) == 0)
	{
		path = find_env_var_in_state(shell_state->env, "OLDPWD");
		if (!path)
		{
			ft_putstr_fd("minishell: cd: OLDPWD not set\n", STDERR_FILENO);
			return (shell_state->last_exit_status = 1, NULL);
		}
		*print_path = 1;
	}
	else
		path = args[1];
	return (path);
}

static int	change_directory(const char *path, t_shell_state *shell_state)
{
	if (chdir(path) != 0)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd((char *)path, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
		ft_putendl_fd("No such file or directory", STDERR_FILENO);
		shell_state->last_exit_status = 1;
		return (0);
	}
	return (1);
}

static void	update_pwd_vars(const char *current_pwd, t_shell_state *shell_state,
		int print_path)
{
	char	new_pwd_buffer[4096];

	if (getcwd(new_pwd_buffer, sizeof(new_pwd_buffer)) != NULL)
	{
		set_env_var("OLDPWD", current_pwd, shell_state, false);
		set_env_var("PWD", new_pwd_buffer, shell_state, false);
		shell_state->last_exit_status = 0;
		if (print_path)
			ft_putendl_fd(new_pwd_buffer, STDOUT_FILENO);
	}
	else
	{
		ft_putstr_fd("minishell:", STDERR_FILENO);
		ft_putstr_fd("cd: error retrieving current directory: getcwd: ",
			STDERR_FILENO);
		ft_putendl_fd("No such file or directory", STDERR_FILENO);
		shell_state->last_exit_status = 1;
	}
}

void	cd_command(char **args, t_shell_state *shell_state)
{
	const char	*path_to_cd;
	char		*current_pwd_value;
	int			print_path_after_success;

	current_pwd_value = find_env_var_in_state(shell_state->env, "PWD");
	path_to_cd = get_cd_path(args, shell_state, &print_path_after_success);
	if (!path_to_cd)
		return ;
	if (change_directory(path_to_cd, shell_state))
		update_pwd_vars(current_pwd_value, shell_state,
			print_path_after_success);
}
