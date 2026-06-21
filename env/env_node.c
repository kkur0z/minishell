/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_node.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/28 11:26:38 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/30 19:22:04 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static int	populate_env_node_strings(t_env_var *node, const char *key,
		const char *value)
{
	node->key = ft_strdup(key);
	if (!node->key)
		return (0);
	if (value)
	{
		node->value = ft_strdup(value);
		if (!node->value)
		{
			free(node->key);
			return (0);
		}
	}
	else
		node->value = NULL;
	return (1);
}

t_env_var	*new_env_node(char *key, char *value, bool exported)
{
	t_env_var	*new_node;

	if (!key)
		return (NULL);
	new_node = (t_env_var *)malloc(sizeof(t_env_var));
	if (!new_node)
		return (NULL);
	if (!populate_env_node_strings(new_node, key, value))
	{
		free(new_node);
		return (NULL);
	}
	new_node->exported = exported;
	new_node->next = NULL;
	return (new_node);
}

void	add_env_node_to_list(t_env_var **list_head, t_env_var *new_node)
{
	t_env_var	*current;

	if (!list_head || !new_node)
		return ;
	if (*list_head == NULL)
	{
		*list_head = new_node;
		return ;
	}
	current = *list_head;
	while (current->next != NULL)
		current = current->next;
	current->next = new_node;
}

t_env_var	*find_env_node(t_env_var *list_head, char *key)
{
	t_env_var	*current;
	size_t		key_len;

	if (!key)
		return (NULL);
	key_len = ft_strlen(key);
	current = list_head;
	while (current != NULL)
	{
		if (ft_strlen(current->key) == key_len && ft_strncmp(current->key, key,
				key_len) == 0)
		{
			return (current);
		}
		current = current->next;
	}
	return (NULL);
}
