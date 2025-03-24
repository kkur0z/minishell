/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/19 22:47:37 by kkurose           #+#    #+#             */
/*   Updated: 2025/03/24 15:19:37 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tokenizer.h"

// static size_t	ft_wordlen(char *s)
// {
// 	size_t	i;

// 	i = 0;
// 	while (s[i] && is_blank(s[i]))
// 		i++;
// 	return (i);
// }

// static size_t	word_count(char *s)
// {
// 	size_t	i;
// 	size_t	count;

// 	i = 0;
// 	count = 0;
// 	while (s[i])
// 	{
// 		if (!is_blank(s[i]) && (is_blank(s[i + 1]) || !s[i + 1]))
// 			count++;
// 		i++;
// 	}
// 	return (count);
// }

// static char	*ft_word(char *s)
// {
// 	size_t	wordlen;
// 	size_t	i;
// 	char	*word;

// 	i = 0;
// 	wordlen = ft_wordlen(s);
// 	word = (char *)malloc(sizeof(char) * (wordlen + 1));
// 	if (word == NULL)
// 		return (NULL);
// 	while (i < wordlen)
// 	{
// 		word[i] = s[i];
// 		i++;
// 	}
// 	word[i] = 0;
// 	return (word);
// }

char	**free_strs(char **strs, size_t i)
{
	while (i-- > 0)
		free(strs[i]);
	free(strs);
	return (NULL);
}

// char	**ft_split(char const *s)
// {
// 	char	**strs;
// 	size_t	i;

// 	i = 0;
// 	strs = malloc(sizeof(char *) * (word_count((char *)s) + 1));
// 	if (!strs)
// 		return (NULL);
// 	while (*s)
// 	{
// 		while (is_blank(*s))
// 			s++;
// 		if (*s)
// 		{
// 			strs[i] = ft_word((char *)s);
// 			if (!strs[i])
// 				return (free_strs(strs, i));
// 			i++;
// 		}
// 		while (*s && !is_blank(*s))
// 			s++;
// 	}
// 	strs[i] = 0;
// 	return (strs);
// }
