/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 22:33:23 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/25 21:45:36 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

// utility functions from libft (later to be removed)
static void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}

static void	ft_putstr_fd(char *s, int fd)
{
	size_t	i;

	i = 0;
	while (s[i])
		write(fd, &s[i++], 1);
}

static void	ft_putendl_fd(char *s, int fd)
{
	ft_putstr_fd(s, fd);
	ft_putchar_fd('\n', fd);
}

static int	handle_heredoc(t_heredoc **heredoc_list)
{
	char		*line;
	int			pfd[2];
	t_heredoc	*cur;

	if (!heredoc_list || !(*heredoc_list))
		return (-1);
		
	cur = *heredoc_list;
	
	if (pipe(pfd) == -1)
	{
		perror("pipe");
		return (-1);
	}
	while (1)
	{
		line = readline("> ");
		if (!line)
			break ;
		if (strcmp(line, cur->delimiter) == 0)
		{
			printf("caught\n");
			free(line);
			break ;
		}
		ft_putendl_fd(line, pfd[1]);
		free(line);
	}
    close(pfd[1]);

	*heredoc_list = cur->next;
	free(cur->delimiter);
	free(cur);
	return (pfd[0]);
}

static int		open_redirfile(t_redirect *redir)
{
	if (redir->redirect_type == REDIR_IN)
		redir->file_fd = open(redir->filename, O_RDONLY);
	else if (redir->redirect_type == REDIR_OUT)
		redir->file_fd = open(redir->filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	else if (redir->redirect_type == REDIR_APP)
		redir->file_fd = open(redir->filename, O_CREAT | O_WRONLY | O_APPEND, 0644);
	else if (redir->redirect_type == REDIR_HEREDOC)
		redir->file_fd = handle_heredoc(&(redir->heredoc_list));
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
	if (redir->redirect_type == REDIR_NULL)
		return (-1);
	if (redir->redirect_type == REDIR_IN)
		redir->target_fd = STDIN_FILENO;
	else if (redir->redirect_type == REDIR_OUT || redir->redirect_type == REDIR_APP)
		redir->target_fd = STDOUT_FILENO;
	else if (redir->redirect_type == REDIR_HEREDOC)
		return (0);
	else if (redir->redirect_type == REDIR_ERR)
		redir->target_fd = STDERR_FILENO;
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
		else if (set_target_fd(redir) == 0 && open_redirfile(redir) == -1)
			perror("open");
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
