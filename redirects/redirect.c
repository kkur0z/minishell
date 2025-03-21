/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 22:33:23 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/21 15:42:29 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

int		open_redirfile(t_redirects *redir)
{
	// ToDo: redirect_in
	if (redir->redirect_type == REDIR_IN)
		redir->file_fd = open(redir->filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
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

int		stash_fd(t_redirects *redir)
{
	redir->stashed_fd = dup(redir->target_fd);
	if (redir->stashed_fd == -1)
	{
		// perror("dup");
		return (-1);
	}
	return (0);
}

static int		set_target_fd(t_redirects *redir)
{
	if (redir->redirect_type == REDIR_NULL)
		return (-1);
	if (redir->redirect_type == REDIR_IN)
		redir->target_fd = STDIN_FILENO;
	else if (redir->redirect_type == REDIR_OUT || redir->redirect_type == REDIR_APP)
		redir->target_fd = STDOUT_FILENO;
	else
		redir->target_fd = STDERR_FILENO;
	return (1);
}

void	redirects(t_ASTNode *cmd)
{
	size_t		i;
	t_redirects	*redir;

	if (cmd->type != NODE_COMMAND || !cmd->redirects)
		return ;
	i = 0;
	
	while (i < 3)
	{
		redir = &(cmd->redirects[i]);
		if (set_target_fd(redir) == 1)
		{
			// printf("Before redirects\n");
			// printf("cmd->redirects[%zu]->filename: %s\n", i, redir->filename);
			// printf("cmd->redirects[%zu]->file_fd: %d\n", i, redir->file_fd);
			// printf("cmd->redirects[%zu]->target_fd: %d\n", i, redir->target_fd);
			// printf("cmd->redirects[%zu]->stashed_fd: %d\n\n", i, redir->stashed_fd);
			// printf("After redirects\n");
			if (open_redirfile(redir) == -1)
				perror("open");
			if (stash_fd(redir) == -1)
				perror("dup");
			if (dup2(redir->file_fd, redir->target_fd) == -1)
				perror("dup2");
			// printf("cmd->redirects[%zu]->filename: %s\n", i, redir->filename);
			// printf("cmd->redirects[%zu]->file_fd: %d\n", i, redir->file_fd);
			// printf("cmd->redirects[%zu]->target_fd: %d\n", i, redir->target_fd);
			// printf("cmd->redirects[%zu]->stashed_fd: %d\n\n", i, redir->stashed_fd);
			close(redir->file_fd);
		}
		i++;
	}
	return ;
}

void	reset_redirects(t_ASTNode *cmd)
{
	size_t		i;
	t_redirects	*redir;
	if (cmd->type != NODE_COMMAND || !cmd->redirects)
	return ;
	i = 0;
	printf("After reset_redirects\n");
	while (i < 3)
	{
		redir = &(cmd->redirects[i]);
		if (redir->stashed_fd != -1)
		{
			if (dup2(redir->stashed_fd, redir->target_fd) == -1)
				perror("dup2");
			close(redir->stashed_fd);
			// printf("cmd->redirects[%zu]->filename: %s\n", i, redir->filename);
			// printf("cmd->redirects[%zu]->file_fd: %d\n", i, redir->file_fd);
			// printf("cmd->redirects[%zu]->target_fd: %d\n", i, redir->target_fd);
			// printf("cmd->redirects[%zu]->stashed_fd: %d\n\n", i, redir->stashed_fd);
		}
		i++;
	}
}
