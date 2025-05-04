/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirects_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/26 18:20:26 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/04 20:24:23 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "redirects.h"

void	reset_redirects(t_ASTNode *cmd, t_shell_state *shell_state)
{
	t_redir_node	*curr;
	
	if (cmd->type != NODE_COMMAND || !cmd->redirects || !cmd->redirects->head)
		return ;
	(void)shell_state;
	curr = cmd->redirects->head;
	while (curr)
	{
		if (curr->stashed_fd != -1)
		{
			if (dup2(curr->stashed_fd, curr->target_fd) == -1)
				perror("dup2");
			close(curr->stashed_fd);
			curr->stashed_fd = -1;
		}
		if (curr->file_fd != -1)
		{
			close(curr->file_fd);
			curr->file_fd = -1;
		}
		curr = curr->next;
	}
	return ;
}
