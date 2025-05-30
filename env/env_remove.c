/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_remove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 01:05:07 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:22:10 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	remove_env_variable_from_list(char *var_name,
		t_shell_state *shell_state)
{
	t_env_var	*current;
	t_env_var	*prev;

	if (!var_name || !shell_state || !shell_state->env_list)
		return ;
	current = shell_state->env_list;
	prev = NULL;
	while (current != NULL)
	{
		if (ft_strcmp(current->key, var_name) == 0)
		{
			if (prev == NULL)
				shell_state->env_list = current->next;
			else
				prev->next = current->next;
			free(current->key);
			if (current->value)
				free(current->value);
			free(current);
			return ;
		}
		prev = current;
		current = current->next;
	}
}

void	unset_command(char **args, t_shell_state *shell_state)
{
	int	i;

	shell_state->last_exit_status = 0;
	if (!args[1])
	{
		return ;
	}
	i = 1;
	while (args[i])
	{
		if (!is_valid_identifier(args[i]))
		{
			ft_putstr_fd("minishell: unset: `", STDERR_FILENO);
			ft_putstr_fd(args[i], STDERR_FILENO);
			ft_putstr_fd("': not a valid identifier\n", STDERR_FILENO);
			shell_state->last_exit_status = 1;
		}
		else
		{
			remove_env_variable_from_list(args[i], shell_state);
		}
		i++;
	}
}

void	free_env_list(t_env_var *list_head)
{
	t_env_var	*current;
	t_env_var	*next_node;

	current = list_head;
	while (current != NULL)
	{
		next_node = current->next;
		free(current->key);
		if (current->value)
			free(current->value);
		free(current);
		current = next_node;
	}
}
