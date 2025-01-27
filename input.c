/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/07 21:54:00 by lchuang           #+#    #+#             */
/*   Updated: 2025/01/22 13:43:17 by lchuang          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	count_words(const char *input)
{
	int	word_count;
	int	i;

	i = 0;
	word_count = 0;
	while (input[i])
	{
		if ((i == 0 || input[i - 1] == ' ') && input[i] != ' ')
			word_count++;
		i++;
	}
	return (word_count);
}

int	word_length(const char *input, int pos)
{
	int	length;
	int	start;

	length = 0;
	start = pos;
	while (input[pos] && input[pos] != ' ')
		pos++;
	length = pos - start;
	return (length);
}

char	*extract_word(const char *input, int pos)
{
	char	*word;
	int		i;
	int		start;
	int		len;

	start = pos;
	len = word_length(input, pos);
	word = malloc(sizeof(char) * (len + 1));
	if (!word)
		return (NULL);
	i = 0;
	while (i < len && input[start + i])
	{
		word[i] = input[start + i];
		i++;
	}
	while (i < len)
	{
		word[i] = '\0';
		i++;
	}
	return (word);
}

char	**split_input(const char *input)
{
	int		i;
	int		j;
	char	**array_string;

	i = 0;
	j = 0;
	array_string = malloc(sizeof(char *) * (count_words(input) + 1));
	if (!array_string)
		return (NULL);
	while (input[i])
	{
		if (input[i] != ' ')
		{
			array_string[j] = extract_word(input, i);
			i = i + word_length(input, i);
			if (!array_string[j])
				return (NULL);
			j++;
		}
		else
			i++;
	}
	array_string[j] = NULL;
	return (array_string);
}
