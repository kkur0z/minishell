/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 02:28:48 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/17 03:05:40 by kkurose          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "expand.h"

void	append_char(char **s, char c)
{
	size_t	size;
	char	*new;

	size = 2;
	if (*s)
		size += ft_strlen(*s);
	new = malloc(size);
	if (!new)
	{
		ft_putstr_fd("malloc", STDERR_FILENO);
		return ;
	}
	if (*s)
		ft_strlcpy(new, *s, size);
	new[size - 2] = c;
	new[size - 1] = '\0';
	if (*s)
		free(*s);
	*s = new;
}

bool	is_variable(char *s)
{
	return (s[0] == '$' && (ft_isalnum(s[1]) || s[1] == '_'));
}

void	expand_variable_str(char **dst, char **rest,
	char *p, t_shell_state *shell_state)
{
	char	*name;
	char	*value;

	name = ft_calloc(1, sizeof(char));
	if (!name)
	{
		ft_putstr_fd("calloc", STDERR_FILENO);
		return ;
	}
	p++;
	append_char(&name, *p++);
	while ((ft_isalnum(*p) || *p == '_'))
		append_char(&name, *p++);
	value = find_env_var_in_state(shell_state->env, name);
	free(name);
	if (value)
		while (*value)
			append_char(dst, *value++);
	*rest = p;
}
