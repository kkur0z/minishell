/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/08 11:08:19 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/11 22:19:30 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

volatile sig_atomic_t	g_signal_status = 0;

void	sigint_handler(int signum)
{
	extern int	rl_done;
	
	printf("\nrl_done in sigint_handler: %d\n", rl_done);
	if (g_signal_status == INTERACTIVE)
	{
		write(STDOUT_FILENO, "\n", 1);
		rl_on_new_line();
		rl_replace_line("", 0);
		rl_redisplay();
		rl_done = 1;
		g_signal_status = signum;
	}
	else
	{
		write(STDOUT_FILENO, "\n", 1);
		g_signal_status = signum;
	}
}

void	set_signal(int argc, char **argv)
{
	struct sigaction	sa_int;
	struct sigaction	sa_quit;

	(void)argc;
	(void)argv;
	sigemptyset(&sa_int.sa_mask);
	sa_int.sa_handler = sigint_handler;
	// sa_int.sa_flags = SA_RESTART;
	sa_int.sa_flags = 0;
	sigaction(SIGINT, &sa_int, NULL);
	sigemptyset(&sa_quit.sa_mask);
	sa_quit.sa_handler = SIG_IGN;
	sa_quit.sa_flags = 0;
	sigaction(SIGQUIT, &sa_quit, NULL);
}
