/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 17:04:20 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/10 14:20:09 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

// int	read_heredoc(char *delimiter)
// {
// 	char	*line;
// 	int		pfd[2];
	
// 	if (pipe(pfd) == -1)
// 	{
// 		perror("pipe");
// 		return (-1);
// 	}
// 	while (1)
// 	{
// 		line = readline("> ");
// 		if (!line)
// 			break ;
// 		if (strcmp(line, delimiter) == 0)
// 		{
// 			free(line);
// 			break ;
// 		}
// 		ft_putendl_fd(line, pfd[1]);
// 		free(line);
// 	}
// 	close(pfd[1]);
// 	return (pfd[0]);
// }

int	read_heredoc(char *delimiter)
{
	int					pfd[2];
	pid_t				pid;
	int					status;
	struct sigaction	sa;
	struct sigaction	sa_old;
	char				*line;

	if (pipe(pfd) == -1)
	{
		perror("pipe");
		return (-1);
	}

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		close(pfd[0]);
		close(pfd[1]);
		return (-1);
	}

	if (pid == 0)
	{
		sigemptyset(&sa.sa_mask);
		sa.sa_handler = SIG_DFL;
		sa.sa_flags = 0;
		sigaction(SIGINT, &sa, &sa_old);

		close(pfd[0]);

		while (1)
		{
			line = readline("> ");
			if (!line)
				exit(1);
			if (strcmp(line, delimiter) == 0)
			{
				free(line);
				break;
			}
			ft_putendl_fd(line, pfd[1]);
			free(line);
		}
		close(pfd[1]);
		exit(0);
	}
	else
	{
		close(pfd[1]);
		waitpid(pid, &status, 0);
		sigaction(SIGINT, &sa_old, NULL);

		if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
		{
			write(STDOUT_FILENO, "\n", 1);
			close(pfd[0]);
			g_signal_status = SIGINT;
			errno = EINTR;
			return (-1);
		}
		return (pfd[0]);
	}
}

void	handle_heredoc(t_ASTNode *cmd, t_redir_node **curr, bool *error)
{
	*curr = cmd->redirects->head;
	while (*curr && !(*error))
	{
		if ((*curr)->type == REDIR_HEREDOC)
		{
			set_target_fd(*curr);
			if (open_redirfile(*curr) == -1)
				*error = true;
			if (stash_fd(*curr, cmd->redirects) == -1)
				*error = true;
		}
		*curr = (*curr)->next;
	}
	return ;
}

void	apply_heredoc(t_redir_node *heredoc, bool *error)
{
	if (heredoc->file_fd != -1)
	{
		if (dup2(heredoc->file_fd, heredoc->target_fd) == -1)
		{
			perror("dup2");
			*error = true;
		}
		close(heredoc->file_fd);
		heredoc->file_fd = -1;
	}
	return ;
}
