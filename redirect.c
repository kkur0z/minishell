/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 22:33:23 by kkurose           #+#    #+#             */
/*   Updated: 2025/02/09 22:37:07 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include <fcntl.h> 
#include <string.h>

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
