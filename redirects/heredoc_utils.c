/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/11 00:40:04 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/30 02:13:31 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

int	setup_signal_ignore(struct sigaction *sa_restore)
{
	struct sigaction	sa_ignore;

	sigemptyset(&sa_ignore.sa_mask);
	sa_ignore.sa_handler = SIG_IGN;
	sa_ignore.sa_flags = 0;
	if (sigaction(SIGINT, &sa_ignore, sa_restore) == -1)
	{
		perror("sigaction");
		return (-1);
	}
	return (0);
}

void	restore_signal(struct sigaction *sa_restore)
{
	sigaction(SIGINT, sa_restore, NULL);
}

static char	*expand_in_heredoc(char *heredoc_input, t_shell_state *shell_state)
{
	char	*expanded;
	char	*p;

	if (!heredoc_input)
		return (NULL);
	p = heredoc_input;
	expanded = ft_calloc(1, sizeof(char));
	if (!expanded)
	{
		perror("malloc");
		return (NULL);
	}
	while (*p)
	{
		if (is_variable(p))
		{
			expand_variable_str(&expanded, &p, p, shell_state);
		}
		else
			append_char(&expanded, *p++);
	}
	free(heredoc_input);
	return (expanded);
}

void	heredoc_child_process(char *delimiter, bool is_quoted_delimiter,
		int *pfd, t_shell_state *shell_state)
{
	char				*line;
	struct sigaction	sa_default;

	sigemptyset(&sa_default.sa_mask);
	sa_default.sa_handler = SIG_DFL;
	sa_default.sa_flags = 0;
	sigaction(SIGINT, &sa_default, NULL);
	close(pfd[0]);
	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (ft_strcmp(line, delimiter) == 0)
		{
			free(line);
			break ;
		}
		if (!is_quoted_delimiter)
			line = expand_in_heredoc(line, shell_state);
		ft_putendl_fd(line, pfd[1]);
		free(line);
	}
	close(pfd[1]);
	exit(0);
}

int	handle_heredoc_exit_status(int status, int read_fd)
{
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		close(read_fd);
		g_signal_status = SIGINT;
		errno = EINTR;
		rl_on_new_line();
# ifndef READLINE_APPLE
		rl_replace_line("", 0);
# endif
		write(STDOUT_FILENO, "\n", 1);
		return (-1);
	}
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
	{
		close(read_fd);
		return (-1);
	}
	return (read_fd);
}
