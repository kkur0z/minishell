/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 22:33:23 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/24 23:47:33 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

static int	init_heredoc()
{
	return (0);
}

static int		open_redirfile(t_redirect *redir)
{
	if (redir->redirect_type == REDIR_IN)
		redir->file_fd = open(redir->filename, O_RDONLY);
	else if (redir->redirect_type == REDIR_OUT)
		redir->file_fd = open(redir->filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	else if (redir->redirect_type == REDIR_APP)
		redir->file_fd = open(redir->filename, O_CREAT | O_WRONLY | O_APPEND, 0644);
	else if (redir->redirect_type == REDIR_ERR)
		redir->file_fd = open(redir->filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (redir->file_fd == -1)
	{
		perror("open");
		return (-1);
	}
	return (0);
}

int		stash_fd(t_redirect *redir)
{
	redir->stashed_fd = dup(redir->target_fd);
	if (redir->stashed_fd == -1)
	{
		// perror("dup");
		return (-1);
	}
	return (0);
}

static int		set_target_fd(t_redirect *redir)
{
	if (redir->redirect_type == REDIR_IN)
		redir->target_fd = STDIN_FILENO;
	else if (redir->redirect_type == REDIR_OUT || redir->redirect_type == REDIR_APP)
		redir->target_fd = STDOUT_FILENO;
	else if (redir->redirect_type == REDIR_ERR)
		redir->target_fd = STDERR_FILENO;
	else
		return (-1);
	return (1);
}

void	redirects(t_ASTNode *cmd)
{
	size_t		i;
	t_redirect	*redir;

	if (cmd->type != NODE_COMMAND || !cmd->redirects)
		return ;
	i = 0;
	
	while (i < 3)
	{
		redir = &(cmd->redirects[i]);
		if (set_target_fd(redir) == 1)
		{
			if (open_redirfile(redir) == -1)
				perror("open");
			if (stash_fd(redir) == -1)
				perror("dup");
			if (dup2(redir->file_fd, redir->target_fd) == -1)
				perror("dup2");
			close(redir->file_fd);
		}
		i++;
	}
	return ;
}

void	reset_redirects(t_ASTNode *cmd)
{
	size_t		i;
	t_redirect	*redir;
	if (cmd->type != NODE_COMMAND || !cmd->redirects)
	return ;
	i = 0;
	while (i < 3)
	{
		redir = &(cmd->redirects[i]);
		if (redir->stashed_fd != -1)
		{
			if (dup2(redir->stashed_fd, redir->target_fd) == -1)
				perror("dup2");
			close(redir->stashed_fd);
		}
		i++;
	}
}
