/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirects.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 17:02:35 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/11 15:23:19 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

int	open_redirfile(t_redir_node *redir, t_shell_state *shell_state)
{
	if (redir->type == REDIR_IN)
		redir->file_fd = open(redir->filename, O_RDONLY);
	else if (redir->type == REDIR_OUT)
		redir->file_fd = open(redir->filename,
				O_CREAT | O_WRONLY | O_TRUNC, 0644);
	else if (redir->type == REDIR_APP)
		redir->file_fd = open(redir->filename,
				O_CREAT | O_WRONLY | O_APPEND, 0644);
	else if (redir->type == REDIR_HEREDOC)
		redir->file_fd = read_heredoc(redir->delimiter,
				redir->quoted_delimiter, shell_state);
	else if (redir->type == REDIR_ERR)
		redir->file_fd = open(redir->filename,
				O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (redir->file_fd == -1)
	{
		if (redir->type != REDIR_HEREDOC)
			perror(redir->filename);
		// else
		// 	perror("heredoc");
		return (-1);
	}
	return (0);
}

void	set_target_fd(t_redir_node *redir)
{
	if (redir->type == REDIR_IN || redir->type == REDIR_HEREDOC)
		redir->target_fd = STDIN_FILENO;
	else if (redir->type == REDIR_OUT || redir->type == REDIR_APP)
		redir->target_fd = STDOUT_FILENO;
	else if (redir->type == REDIR_ERR)
		redir->target_fd = STDERR_FILENO;
}

int	stash_fd(t_redir_node *redir, t_redirects *redirects)
{
	bool	*already_stashed;

	already_stashed = redirects->fd_stash_status;
	if (redir->target_fd != -1 && !already_stashed[redir->target_fd])
	{
		redir->stashed_fd = dup(redir->target_fd);
		if (redir->stashed_fd == -1)
		{
			perror("dup");
			return (-1);
		}
		already_stashed[redir->target_fd] = true;
	}
	else
		redir->stashed_fd = -1;
	return (0);
}

void	apply_redirections(t_ASTNode *cmd, t_redir_node **curr,
	bool *error, t_shell_state *shell_state)
{
	*curr = cmd->redirects->head;
	while (*curr && !(*error))
	{
		if ((*curr)->type != REDIR_HEREDOC)
		{
			set_target_fd(*curr);
			if (open_redirfile(*curr, shell_state) == -1)
				*error = true;
			else
			{
				if (stash_fd(*curr, cmd->redirects) == -1)
					*error = true;
				else if (dup2((*curr)->file_fd, (*curr)->target_fd) == -1)
				{
					perror("dup2");
					*error = true;
				}
				close((*curr)->file_fd);
			}
		}
		else if ((*curr)->file_fd != -1)
			apply_heredoc(*curr, error);
		*curr = (*curr)->next;
	}
}

int	redirects(t_ASTNode *cmd, t_shell_state *shell_state)
{
	t_redir_node	*curr;
	bool			error;

	error = false;
	if (cmd->type != NODE_COMMAND || !cmd->redirects || !cmd->redirects->head)
		return (0);
	handle_heredoc(cmd, &curr, &error, shell_state);
	if (errno == EINTR && g_signal_status == SIGINT)
	{
		shell_state->last_exit_status = 130;
		error = true;
		g_signal_status = INTERACTIVE;
	}
	if (!error)
		apply_redirections(cmd, &curr, &error, shell_state);
	if (error)
	{
		reset_redirects(cmd, shell_state);
		if (shell_state->last_exit_status != 130)
			shell_state->last_exit_status = 1;
		return (-1);
	}
	return (0);
}
