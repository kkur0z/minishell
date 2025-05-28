/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/09 16:24:23 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/28 11:16:44 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static const char	*get_cd_path(char **args, t_shell_state *shell_state,
		int *print_path)
{
	char	*allocated_path;

	*print_path = 0;
	allocated_path = NULL;
	if (!args[1] || (args[1] && args[1][0] == '~'))
	{
		if ((args[1][1] == '\0' || args[1][1] == '/'))
		{
			allocated_path = get_path_for_home_dir(args, shell_state);
			return (allocated_path);
		}
	}
	else if (args[1] && ft_strncmp(args[1], "-", 2) == 0)
	{
		allocated_path = get_path_for_oldpwd(shell_state, print_path);
		return (allocated_path);
	}
	return (args[1]);
}

static int	change_directory(const char *path, t_shell_state *shell_state)
{
	if (chdir(path) != 0)
	{
		ft_putstr_fd("minishell: cd: ", STDERR_FILENO);
		ft_putstr_fd((char *)path, STDERR_FILENO);
		ft_putstr_fd(": ", STDERR_FILENO);
		ft_putendl_fd(strerror(errno), STDERR_FILENO);
		shell_state->last_exit_status = 1;
		return (0);
	}
	return (1);
}

static char	*finalize_cd_path(const char *path_const, char **args,
		t_shell_state *shell_state, char *pwd_to_free_on_error)
{
	char	*modifiable_path;

	if (path_const == args[1])
	{
		modifiable_path = ft_strdup(path_const);
		if (!modifiable_path && path_const != NULL)
		{
			free(pwd_to_free_on_error);
			perror("minishell: cd: ft_strdup error for path");
			shell_state->last_exit_status = 1;
			return (NULL);
		}
	}
	else
	{
		modifiable_path = (char *)path_const;
	}
	return (modifiable_path);
}

void	cd_command(char **args, t_shell_state *shell_state)
{
	const char	*path_to_cd_const;
	char		*path_to_cd_modifiable;
	char		*current_pwd_value;
	int			print_path_after_success;

	current_pwd_value = get_current_pwd_value(shell_state);
	path_to_cd_const = get_cd_path(args, shell_state,
			&print_path_after_success);
	if (!path_to_cd_const)
	{
		free(current_pwd_value);
		return ;
	}
	path_to_cd_modifiable = finalize_cd_path(path_to_cd_const, args,
			shell_state, current_pwd_value);
	if (!path_to_cd_modifiable)
		return ;
	if (change_directory(path_to_cd_modifiable, shell_state))
	{
		update_pwd_vars(current_pwd_value, shell_state,
			print_path_after_success);
	}
	free(current_pwd_value);
	free(path_to_cd_modifiable);
}
