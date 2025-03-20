/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 22:33:23 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/20 15:35:43 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

void	redirect_out(char **argv, char *redirect, char *command, char *filename) {
	int	fd;

	fd = -1;
	if (strcmp(redirect, ">") == 0)
		fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	else if (strcmp(redirect, ">>") == 0)
		fd = open(filename, O_CREAT | O_WRONLY | O_APPEND, 0644);
	if (fd == -1) {
		perror("open");
		return ;
	}

	dup2(fd, STDOUT_FILENO);
	close(fd);

	// char *args[] = {command, NULL};
	execve(command, argv, NULL);
	perror("execvp");
	return ;
}

void	redirect(t_ASTNode *node) {
	int		fd;
	size_t	i;

	if (node->type != NODE_COMMAND || !node->redirects)
		return ;
	(void) fd;
	i = 0;
	if (node->redirects[0].redirect_type == REDIR_IN)
		printf("REDIR_IN detected\n") ;
	if (node->redirects[1].redirect_type == REDIR_OUT)
		printf("REDIR_OUT detected\n") ;
	else if (node->redirects[1].redirect_type == REDIR_APP)
		printf("REDIR_APP detected\n") ;
	if (node->redirects[2].redirect_type == REDIR_ERR)
		printf("REDIR_ERR detected\n") ;
	return ;
}
