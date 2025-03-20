/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirect.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/09 22:33:23 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/21 00:24:50 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

void	redir_out(t_ASTNode *cmd, t_redirects *redir, int target_fd)
{
	int	fd;
	int	stashed_fd;

	fd = open(redir->filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd == -1)
	{
		perror("open");
		return ;
	}
	stashed_fd = dup(target_fd);
	if (stashed_fd == -1)
	{
		perror("dup");
		return ;
	}
	dup2(fd, target_fd);
	close(fd);
	
	// execute the command
	execve(cmd->args[0], cmd->args, NULL);
	perror("execvp");
	
	dup2(stashed_fd, target_fd);
	close(stashed_fd);
}

void	redir_apnd(t_redirects *redir, int target_fd)
{
	int	fd;
	int	stashed_fd;

	fd = open(redir->filename, O_CREAT | O_WRONLY | O_APPEND, 0644);
	if (fd == -1)
	{
		perror("open");
		return ;
	}
	stashed_fd = dup(target_fd);
	if (stashed_fd == -1)
	{
		perror("dup");
		return ;
	}
	dup2(fd, target_fd);
	close(fd);
	
	// execute the command
	
	dup2(stashed_fd, target_fd);
	close(stashed_fd);
}

int		set_target_fd(t_redirects *redir)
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

void	redirect(t_ASTNode *cmd) {
	size_t	i;

	if (cmd->type != NODE_COMMAND || !cmd->redirects)
		return ;
	// if (cmd->redirects[0].redirect_type == REDIR_IN)
	// 	printf("REDIR_IN detected\n");
	// if (cmd->redirects[1].redirect_type == REDIR_OUT)
	// 	redir_out(cmd, cmd->redirects, STDOUT_FILENO);
	// else if (cmd->redirects[1].redirect_type == REDIR_APP)
	// 	printf("REDIR_APP detected\n");
	// if (cmd->redirects[2].redirect_type == REDIR_ERR)
	// 	printf("REDIR_ERR detected\n");
	i = 0;
	while (i < 3)
	{
		if (set_target_fd(&(cmd->redirects[i])))
		{
				
		}
	}
	return ;
}

// int main(int argc, char *argv[]) {
//     int fd;
//     int stashed_fd;
// 	int target_fd = STDOUT_FILENO;

//     if (argc != 2)
//         return 1;
// 	fd = open(argv[1], O_CREAT | O_WRONLY | O_APPEND, 0644);
// 	if (fd == -1)
// 	{
// 		perror("open");
// 		return (1);
// 	}
// 	stashed_fd = dup(target_fd);
// 	if (stashed_fd == -1)
// 	{
// 		perror("dup");
// 		return (1);
// 	}
// 	dup2(fd, target_fd);
// 	close(fd);
	
// 	// execute the command
// 	char *args[] = {"/bin/ls", "-l", NULL};
//     char *envp[] = {NULL};

//     printf("Executing /bin/ls -l using execve...\n");

//     if (execve("/bin/ls", args, envp) == -1)
//     {
//         perror("execve");
//         exit(EXIT_FAILURE);
//     }
	
// 	dup2(stashed_fd, target_fd);
// 	close(stashed_fd);
	
//     return (0);
// }