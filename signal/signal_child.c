/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_child.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 11:47:06 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 02:52:44 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "signal.h"

void	set_child_signals(void)
{
	struct sigaction	sa_int;
	struct sigaction	sa_quit;

	g_signal_status = EXECUTING;
	g_signal_status = EXECUTING;
	sigemptyset(&sa_int.sa_mask);
	sa_int.sa_handler = SIG_DFL;
	sa_int.sa_flags = 0;
	sigaction(SIGINT, &sa_int, NULL);
	sigemptyset(&sa_quit.sa_mask);
	sa_quit.sa_handler = SIG_DFL;
	sa_quit.sa_flags = 0;
	sigaction(SIGQUIT, &sa_quit, NULL);
}

void	set_parent_ignore(struct sigaction *old_int, struct sigaction *old_quit)
{
	struct sigaction	sa;

	g_signal_status = EXECUTING;
	if (old_int)
		sigaction(SIGINT, NULL, old_int);
	if (old_quit)
		sigaction(SIGQUIT, NULL, old_quit);
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sa.sa_handler = SIG_IGN;
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGQUIT, &sa, NULL);
}

void	restore_sig_handlers(struct sigaction *old_int,
	struct sigaction *old_quit)
{
	if (old_int)
		sigaction(SIGINT, old_int, NULL);
	if (old_quit)
		sigaction(SIGQUIT, old_quit, NULL);
	g_signal_status = EXECUTING;
}
