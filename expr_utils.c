/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expr_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 22:36:16 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/27 21:12:57 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	handle_exit_status(const char *arg, t_shell_state *shell_state)
{
	if (ft_strcmp(arg, "$?") == 0)
		return (shell_state->last_exit_status);
	return (ft_atoi(arg));
}

static int	perform_operation(int a, int b, const char *op)
{
	if (ft_strcmp(op, "+") == 0)
		return (a + b);
	else if (ft_strcmp(op, "-") == 0)
		return (a - b);
	else if (ft_strcmp(op, "*") == 0)
		return (a * b);
	else if (ft_strcmp(op, "/") == 0)
	{
		if (b == 0)
		{
			ft_putstr_fd("minishell: expr: division by zero\n", STDERR_FILENO);
			return (0);
		}
		return (a / b);
	}
	else if (ft_strcmp(op, "%") == 0)
	{
		if (b == 0)
		{
			ft_putstr_fd("minishell: expr: division by zero\n", STDERR_FILENO);
			return (0);
		}
		return (a % b);
	}
	return (0);
}

void	expr_command(char **args, t_shell_state *shell_state)
{
	int	result;
	int	operand1;
	int	operand2;

	if (!args[1] || !args[2] || !args[3] || args[4])
	{
		ft_putstr_fd("minishell: expr: invalid number of arguments\n",
			STDERR_FILENO);
		shell_state->last_exit_status = 1;
		return ;
	}
	operand1 = handle_exit_status(args[1], shell_state);
	operand2 = handle_exit_status(args[3], shell_state);
	result = perform_operation(operand1, operand2, args[2]);
	ft_putnbr_fd(result, STDOUT_FILENO);
	ft_putchar_fd('\n', STDOUT_FILENO);
	shell_state->last_exit_status = 0;
}
