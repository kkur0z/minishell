/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 11:34:05 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 02:51:37 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SIGNAL_H
# define SIGNAL_H

# include "../minishell.h"

// signal.c
void	sigint_handler(int signum);
void	set_interactive_signals(void);
void	set_signal(int argc, char **argv);

// signal_child.c
void	set_child_signals(void);
void	set_parent_ignore(struct sigaction *old_int,
			struct sigaction *old_quit);
void	restore_sig_handlers(struct sigaction *old_int,
			struct sigaction *old_quit);

#endif