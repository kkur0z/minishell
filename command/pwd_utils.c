/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 22:25:36 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:33:48 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	pwd_command(t_shell_state *shell_state)
{
	char	cwd[4096];

	if (getcwd(cwd, sizeof(cwd)) != NULL)
	{
		ft_putendl_fd(cwd, STDOUT_FILENO);
		shell_state->last_exit_status = 0;
	}
	else
	{
		ft_putstr_fd("minishell: pwd: error retrieving current directory: ",
			STDERR_FILENO);
		ft_putendl_fd(strerror(errno), STDERR_FILENO);
		shell_state->last_exit_status = 1;
	}
}
