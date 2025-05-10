/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 17:04:20 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/11 00:42:05 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

int	read_heredoc(char *delimiter)
{
	int					pfd[2];
	pid_t				pid;
	int					status;
	struct sigaction	sa_restore;

	if (pipe(pfd) == -1)
		return (perror("pipe"), -1);
	if (setup_signal_ignore(&sa_restore) == -1)
		return (close(pfd[0]), close(pfd[1]), -1);
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		restore_signal(&sa_restore);
		return (close(pfd[0]), close(pfd[1]), -1);
	}
	if (pid == 0)
		heredoc_child_process(delimiter, pfd);
	close(pfd[1]);
	waitpid(pid, &status, 0);
	restore_signal(&sa_restore);
	return (handle_heredoc_exit_status(status, pfd[0]));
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
