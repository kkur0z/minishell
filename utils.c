/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/05 16:10:51 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/16 18:39:02 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*ft_strncpy(char *dst, const char *src, size_t len)
{
	size_t	i;

	i = 0;
	while (src[i] && i < len)
	{
		dst[i] = src[i];
		i++;
	}
	while (i < len)
	{
		dst[i] = '\0';
		i++;
	}
	return (dst);
}

int	parse_export(const char *input, char **key, char **value, bool *is_append)
{
	int	i;

	i = 0;
	*is_append = false;
	while (input[i] && input[i] != '=')
		i++;
	if (i == 0)
		return (0);
	if (i > 0 && input[i - 1] == '+')
	{
		*is_append = true;
		i--;
	}
	*key = malloc(sizeof(char) * (i + 1));
	if (!*key)
		return (0);
	ft_strncpy(*key, input, i);
	(*key)[i] = '\0';
	if (!is_valid_identifier(*key))
	{
		return (free(*key), 0);
	}
	if (input[i] == '=')
	{
		*value = malloc(sizeof(char) * (ft_strlen(input) - i
					- (*is_append ? 2 : 1)));
		if (!*value)
		{
			return (free(*key), 0);
		}
		ft_strncpy(*value, &input[i + (*is_append ? 2 : 1)], (ft_strlen(input)
				- i - (*is_append ? 2 : 1)));
		(*value)[ft_strlen(input) - i - (*is_append ? 2 : 1)] = '\0';
	}
	else
		*value = NULL;
	return (1);
}

void	free_split(char **array_string)
{
	int	i;

	if (!array_string)
		return ;
	i = 0;
	while (array_string[i])
	{
		free(array_string[i]);
		i++;
	}
	free(array_string);
}

int	get_assignment_parts(const char *arg, char **key, char **value)
{
	char	*eq_ptr;

	*key = NULL;
	*value = NULL;
	eq_ptr = ft_strchr(arg, '=');
	if (eq_ptr == NULL || eq_ptr == arg)
		return (1);
	*key = ft_substr(arg, 0, eq_ptr - arg);
	if (!(*key))
		return (2);
	*value = ft_strdup(eq_ptr + 1);
	if (!(*value))
	{
		free(*key);
		*key = NULL;
		return (2);
	}
	return (0);
}
void	free_redirects(t_redirects **redirects)
{
	t_redir_node	*curr;
	t_redir_node	*next;

	if (!redirects || !(*redirects))
		return ;
	curr = (*redirects)->head;
	while (curr)
	{
		next = curr->next;
		if (curr->filename)
			free(curr->filename);
		if (curr->delimiter)
			free(curr->delimiter);
		free(curr);
		curr = next;
	}
	free(*redirects);
	*redirects = NULL;
	return ;
}

void	free_ast(t_ASTNode **node)
{
	if (!node || !(*node))
		return ;
	if ((*node)->args)
		free_strs((*node)->args, count_strs((*node)->args));
	if ((*node)->redirects)
		free_redirects(&((*node)->redirects));
	free_ast(&((*node)->left));
	free_ast(&((*node)->right));
	free(*node);
	*node = NULL;
}
