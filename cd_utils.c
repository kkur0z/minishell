/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 16:24:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/16 10:52:25 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	cd_command(char **args, t_shell_state *shell_state)
{
	const char	*path_to_cd;
	char		*current_pwd_value;
	char		new_pwd_buffer[4096];
	int			print_path_after_success;

	print_path_after_success = 0;
	current_pwd_value = find_env_var_in_state(shell_state->env, "PWD");
	if (!args[1] || (args[1] && ft_strncmp(args[1], "~", 1) == 0))
	{
		path_to_cd = find_env_var_in_state(shell_state->env, "HOME");
		if (!path_to_cd)
		{
			ft_putstr_fd("minishell: cd: HOME not set\n", STDERR_FILENO);
			shell_state->last_exit_status = 1;
			return ;
		}
	}
	else if (args[1] && ft_strncmp(args[1], "-", 1) == 0)
	{
		path_to_cd = find_env_var_in_state(shell_state->env, "OLDPWD");
		if (!path_to_cd)
		{
			ft_putstr_fd("minishell: cd: OLDPWD not set\n", STDERR_FILENO);
			shell_state->last_exit_status = 1;
			return ;
		}
		print_path_after_success = 1;
	}
	else
	{
		path_to_cd = args[1];
	}
	if (chdir(path_to_cd) != 0)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd((char *)path_to_cd, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
		ft_putendl_fd(strerror(errno), STDERR_FILENO);
		shell_state->last_exit_status = 1;
	}
	else
	{
		if (getcwd(new_pwd_buffer, sizeof(new_pwd_buffer)) != NULL)
		{
			set_env_var("OLDPWD", current_pwd_value, shell_state, false);
			set_env_var("PWD", new_pwd_buffer, shell_state, false);
			shell_state->last_exit_status = 0;
			if (print_path_after_success)
			{
				ft_putendl_fd(new_pwd_buffer, STDOUT_FILENO);
			}
		}
		else
		{
			ft_putstr_fd("minishell: cd: error retrieving current directory: getcwd: ",
				STDERR_FILENO);
			ft_putendl_fd(strerror(errno), STDERR_FILENO);
			shell_state->last_exit_status = 1;
		}
	}
}
