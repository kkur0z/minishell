/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 17:04:20 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/26 19:04:48 by kkurose          ###   ########.fr       */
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

int	read_heredoc(char *delimiter)
{
	char	*line;
	int		pfd[2];
	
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
		if (strcmp(line, delimiter) == 0)
		{
			free(line);
			break ;
		}
		ft_putendl_fd(line, pfd[1]);
		free(line);
	}
	close(pfd[1]);
	return (pfd[0]);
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
			if (stash_fd(*curr) == -1)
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
