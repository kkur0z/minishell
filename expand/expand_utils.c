/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lchuang <lchuang@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/17 02:28:48 by kkurose           #+#    #+#             */
/*   Updated: 2025/05/27 23:08:04 by lchuang          ###   ########.fr       */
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

void	expand_variable_str(char **dst, char **rest, char *p,
		t_shell_state *shell_state)
{
	char		*name;
	char		*value_from_env;
	t_env_var	*env_node;
	char		*temp_val_status;
	char		*current_p;
	char		*temp_val_env;

	char *value_to_append;
	p++;
	if (*p == '?')
	{
		value_to_append = ft_itoa(shell_state->last_exit_status);
		if (!value_to_append)
		{
			ft_putstr_fd("minishell: ft_itoa error in expand_variable_str for $?\n",
				STDERR_FILENO);
			*rest = p + 1;
			return ;
		}
		temp_val_status = value_to_append;
		while (*temp_val_status)
			append_char(dst, *temp_val_status++);
		free(value_to_append);
		*rest = p + 1;
		return ;
	}
	if (*p == '$')
	{
		*rest = p + 1;
		return ;
	}
	name = ft_calloc(1, sizeof(char));
	if (!name)
	{
		ft_putstr_fd("minishell: calloc error in expand_variable_str\n",
			STDERR_FILENO);
		current_p = p;
		while (*current_p && (ft_isalnum(*current_p) || *current_p == '_'))
			current_p++;
		*rest = current_p;
		return ;
	}
	if (ft_isalnum(*p) || *p == '_')
		append_char(&name, *p++);
	else
	{
		free(name);
		*rest = p;
		return ;
	}
	while ((ft_isalnum(*p) || *p == '_'))
		append_char(&name, *p++);
	env_node = find_env_node(shell_state->env_list, name);
	free(name);
	value_from_env = NULL;
	if (env_node)
		value_from_env = env_node->value;
	if (value_from_env)
	{
		temp_val_env = value_from_env;
		while (*temp_val_env)
			append_char(dst, *temp_val_env++);
	}
	*rest = p;
}
