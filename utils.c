/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kkurose <kkurose@student.42tokyo.jp>       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/05 16:10:51 by lchuang           #+#    #+#             */
/*   Updated: 2025/05/16 21:10:33 by kkurose          ###   ########.fr       */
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

int	parse_export(const char *input, char **key, char **value)
{
	int	i;

	i = 0;
	while (input[i] && input[i] != '=')
		i++;
	if (input[i] != '=' || i == 0)
		return (0);
	*key = malloc(sizeof(char) * (i + 1));
	if (!*key)
		return (0);
	ft_strncpy(*key, input, i);
	(*key)[i] = '\0';
	if (!is_valid_identifier(*key))
	{
		return (free(*key), 0);
	}
	*value = malloc(sizeof(char) * (ft_strlen(input) - i));
	if (!*value)
	{
		return (free(*key), 0);
	}
	ft_strncpy(*value, &input[i + 1], (ft_strlen(input) - i - 1));
	(*value)[ft_strlen(input) - i - 1] = '\0';
	return (1);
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

char	**free_strs(char **strs, size_t i)
{
	while (i-- > 0)
		free(strs[i]);
	free(strs);
	return (NULL);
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
